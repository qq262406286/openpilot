#!/usr/bin/env python3
"""On-device dashcam player for local qcamera.ts recordings."""

from __future__ import annotations

import json
import os
import re
import subprocess
import threading
import time

import pyray as rl
import numpy as np

from openpilot.system.ui.lib.application import gui_app, FontWeight
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.lib.text_measure import measure_text_cached
from openpilot.system.ui.widgets import Widget

REALDATA_DIR = "/data/media/0/realdata"
ROUTE_RE = re.compile(r"^(.+)--([0-9]+)$")
VIDEO_NAMES = ("ecamera.hevc", "fcamera.hevc", "qcamera.ts")
VISIBLE_ROUTES = 8
HEVC_FPS = 20
MIN_HEVC_SIZE = 1_000_000


def _route_time(name: str, path: str) -> tuple[str, str]:
  match = re.match(r"^([0-9]{4}-[0-9]{2}-[0-9]{2})--([0-9]{2}-[0-9]{2}-[0-9]{2})", name)
  if match:
    return match.group(1), match.group(2).replace("-", ":")
  try:
    stamp = os.path.getmtime(path)
    return time.strftime("%Y-%m-%d", time.localtime(stamp)), time.strftime("%H:%M:%S", time.localtime(stamp))
  except OSError:
    return name, ""


def list_recordings() -> list[dict]:
  recordings = []
  try:
    names = os.listdir(REALDATA_DIR)
  except OSError:
    return recordings

  for name in names:
    match = ROUTE_RE.match(name)
    path = os.path.join(REALDATA_DIR, name)
    if match is None or not os.path.isdir(path):
      continue
    video_name = next((candidate for candidate in VIDEO_NAMES if os.path.isfile(os.path.join(path, candidate))), None)
    if video_name is None:
      continue
    video_size = os.path.getsize(os.path.join(path, video_name))
    if video_name.endswith(".hevc") and video_size < MIN_HEVC_SIZE:
      continue
    date, clock = _route_time(name, path)
    recordings.append({"name": name, "path": os.path.join(path, video_name), "video_name": video_name,
                       "date": date, "time": clock, "seq": int(match.group(2)), "size": video_size})

  recordings.sort(key=lambda item: (item["date"], item["time"], item["seq"]), reverse=True)
  return recordings


class DashcamPlayer(Widget):
  def __init__(self):
    super().__init__()
    self._routes: list[dict] = []
    self._selected = 0
    self._route_rects: list[tuple[rl.Rectangle, int]] = []
    self._close_rect = rl.Rectangle(0, 0, 0, 0)
    self._prev_rect = rl.Rectangle(0, 0, 0, 0)
    self._play_rect = rl.Rectangle(0, 0, 0, 0)
    self._next_rect = rl.Rectangle(0, 0, 0, 0)
    self._texture: rl.Texture | None = None
    self._texture_size = (0, 0)
    self._frame_lock = threading.Lock()
    self._latest_frame: bytes | None = None
    self._proc: subprocess.Popen | None = None
    self._reader: threading.Thread | None = None
    self._stop_event = threading.Event()
    self._resume_event = threading.Event()
    self._resume_event.set()
    self._paused = False
    self._ended = False
    self._error = ""
    self._frame_count = 0
    self._video_start_time: float | None = None
    self._video_fps = HEVC_FPS

  def show_event(self) -> None:
    super().show_event()
    self._routes = list_recordings()
    if self._routes:
      self._select_route(0)
    else:
      self._error = tr("No recordings")

  def hide_event(self) -> None:
    self._stop_playback()
    super().hide_event()

  def close(self) -> None:
    self._stop_playback()
    if self._texture is not None:
      rl.unload_texture(self._texture)
      self._texture = None

  def _probe(self, route: dict) -> tuple[int, int, int]:
    input_args = ["-f", "hevc"] if route["video_name"].endswith(".hevc") else []
    output = subprocess.check_output([
      "ffprobe", "-v", "error", *input_args, "-select_streams", "v:0", "-count_packets",
      "-show_entries", "stream=width,height,nb_read_packets", "-of", "json", route["path"],
    ], stderr=subprocess.DEVNULL, timeout=10, text=True)
    stream = json.loads(output)["streams"][0]
    return int(stream["width"]), int(stream["height"]), int(stream.get("nb_read_packets", 0) or 0)

  def _stop_playback(self) -> None:
    self._stop_event.set()
    self._resume_event.set()
    proc = self._proc
    self._proc = None
    if proc is not None:
      try:
        proc.terminate()
        proc.wait(timeout=2)
      except Exception:
        try:
          proc.kill()
        except Exception:
          pass
    if self._reader is not None and self._reader is not threading.current_thread():
      self._reader.join(timeout=2)
    self._reader = None
    with self._frame_lock:
      self._latest_frame = None

  def _reader_loop(self, width: int, height: int, frame_size: int) -> None:
    proc = self._proc
    if proc is None or proc.stdout is None:
      return
    while not self._stop_event.is_set():
      self._resume_event.wait(0.1)
      if self._stop_event.is_set():
        break
      if self._paused:
        continue
      data = proc.stdout.read(frame_size)
      if len(data) != frame_size:
        self._ended = True
        break
      with self._frame_lock:
        self._latest_frame = data
      self._frame_count += 1

  def _select_route(self, index: int) -> None:
    if not self._routes:
      return
    self._selected = max(0, min(index, len(self._routes) - 1))
    route = self._routes[self._selected]
    self._stop_playback()
    self._ended = False
    self._paused = False
    self._error = ""
    self._frame_count = 0
    self._video_start_time: float | None = None
    self._video_fps = HEVC_FPS
    self._stop_event.clear()
    self._resume_event.set()
    try:
      width, height, frame_count = self._probe(route)
      self._texture_size = (width, height)
      self._video_fps = HEVC_FPS
      self._video_start_time = os.path.getmtime(route["path"]) - (frame_count / self._video_fps if frame_count else 60.)
      if self._texture is not None:
        rl.unload_texture(self._texture)
      image = rl.Image(None, width, height, 1, rl.PixelFormat.PIXELFORMAT_UNCOMPRESSED_R8G8B8)
      self._texture = rl.load_texture_from_image(image)
      rl.unload_image(image)
      rl.set_texture_filter(self._texture, rl.TextureFilter.TEXTURE_FILTER_BILINEAR)
      input_args = []
      if route["video_name"].endswith(".hevc"):
        input_args = ["-f", "hevc", "-framerate", str(HEVC_FPS)]
      self._proc = subprocess.Popen([
        "ffmpeg", "-v", "error", "-nostdin", "-re", *input_args, "-i", route["path"], "-map", "0:v:0", "-an",
        "-pix_fmt", "rgb24", "-f", "rawvideo", "pipe:1",
      ], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, bufsize=0)
      self._reader = threading.Thread(target=self._reader_loop, args=(width, height, width * height * 3), daemon=True)
      self._reader.start()
    except Exception as exc:
      self._error = f"{tr('Decode failed')}: {exc}"

  def _update_state(self) -> None:
    if self._texture is None:
      return
    with self._frame_lock:
      frame = self._latest_frame
      self._latest_frame = None
    if frame is not None:
      rgb = np.frombuffer(frame, dtype=np.uint8).reshape((self._texture_size[1], self._texture_size[0], 3))
      rl.update_texture(self._texture, rl.ffi.cast("void *", rl.ffi.from_buffer(rgb)))

  def _timestamp_text(self) -> str:
    if self._video_start_time is None:
      return ""
    stamp = self._video_start_time + self._frame_count / self._video_fps
    return time.strftime("%Y-%m-%d %H:%M:%S", time.localtime(stamp))

  def _draw_button(self, rect: rl.Rectangle, label: str, selected: bool = False) -> None:
    color = rl.Color(74, 112, 154, 255) if selected else rl.Color(48, 48, 48, 255)
    rl.draw_rectangle_rounded(rect, 0.15, 12, color)
    font = gui_app.font(FontWeight.BOLD if selected else FontWeight.NORMAL)
    size = measure_text_cached(font, label, 32)
    rl.draw_text_ex(font, label, rl.Vector2(rect.x + (rect.width - size.x) / 2,
                                           rect.y + (rect.height - size.y) / 2), 32, 0, rl.WHITE)

  def _render(self, rect: rl.Rectangle) -> None:
    rl.draw_rectangle_rec(rect, rl.Color(18, 18, 18, 255))
    title_font = gui_app.font(FontWeight.BOLD)
    rl.draw_text_ex(title_font, tr("Dashcam Player"), rl.Vector2(rect.x + 30, rect.y + 24), 42, 0, rl.WHITE)
    self._close_rect = rl.Rectangle(rect.x + rect.width - 190, rect.y + 20, 160, 62)
    self._draw_button(self._close_rect, tr("Back"))

    list_width = min(560.0, rect.width * 0.33)
    list_rect = rl.Rectangle(rect.x + 25, rect.y + 110, list_width, rect.height - 145)
    rl.draw_rectangle_rounded(list_rect, 0.03, 16, rl.Color(30, 30, 30, 255))
    self._route_rects = []
    if not self._routes:
      rl.draw_text_ex(gui_app.font(FontWeight.NORMAL), self._error or tr("No recordings"),
                      rl.Vector2(list_rect.x + 20, list_rect.y + 20), 28, 0, rl.GRAY)
    else:
      visible = self._routes[:VISIBLE_ROUTES]
      row_height = 72.0
      for i, route in enumerate(visible):
        row = rl.Rectangle(list_rect.x + 12, list_rect.y + 12 + i * row_height, list_rect.width - 24, row_height - 8)
        self._route_rects.append((row, i))
        quality = "HD" if route["video_name"].endswith(".hevc") else "SD"
        self._draw_button(row, f"{route['date']}  {route['time']}  {quality}", i == self._selected)

    video_rect = rl.Rectangle(list_rect.x + list_rect.width + 25, rect.y + 110,
                              rect.width - list_rect.width - 75, rect.height - 240)
    rl.draw_rectangle_rounded(video_rect, 0.02, 16, rl.BLACK)
    if self._texture is not None and self._texture_size[0] > 0:
      scale = min(video_rect.width / self._texture_size[0], video_rect.height / self._texture_size[1])
      width = self._texture_size[0] * scale
      height = self._texture_size[1] * scale
      dst = rl.Rectangle(video_rect.x + (video_rect.width - width) / 2,
                         video_rect.y + (video_rect.height - height) / 2, width, height)
      rl.draw_texture_pro(self._texture, rl.Rectangle(0, 0, self._texture.width, self._texture.height),
                          dst, rl.Vector2(0, 0), 0, rl.WHITE)
    else:
      message = self._error or tr("No recordings")
      rl.draw_text_ex(gui_app.font(FontWeight.NORMAL), message,
                      rl.Vector2(video_rect.x + 25, video_rect.y + 25), 30, 0, rl.GRAY)

    if self._texture is not None:
      status = f"{self._frame_count} frames  {self._texture_size[0]}x{self._texture_size[1]}"
      rl.draw_text_ex(gui_app.font(FontWeight.NORMAL), status,
                      rl.Vector2(video_rect.x + 15, video_rect.y + 12), 22, 0, rl.LIGHTGRAY)

      timestamp = self._timestamp_text()
      if timestamp:
        timestamp_font = gui_app.font(FontWeight.BOLD)
        timestamp_size = measure_text_cached(timestamp_font, timestamp, 28)
        padding_x, padding_y = 14, 9
        timestamp_rect = rl.Rectangle(video_rect.x + video_rect.width - timestamp_size.x - 2 * padding_x - 15,
                                      video_rect.y + 12, timestamp_size.x + 2 * padding_x, timestamp_size.y + 2 * padding_y)
        rl.draw_rectangle_rounded(timestamp_rect, 0.25, 8, rl.Color(0, 0, 0, 165))
        rl.draw_text_ex(timestamp_font, timestamp, rl.Vector2(timestamp_rect.x + padding_x, timestamp_rect.y + padding_y),
                        28, 0, rl.WHITE)

    controls_y = rect.y + rect.height - 100
    self._prev_rect = rl.Rectangle(video_rect.x, controls_y, 160, 62)
    self._play_rect = rl.Rectangle(video_rect.x + 180, controls_y, 180, 62)
    self._next_rect = rl.Rectangle(video_rect.x + 380, controls_y, 160, 62)
    self._draw_button(self._prev_rect, tr("Previous"))
    self._draw_button(self._play_rect, tr("Pause") if self._paused else tr("Play"))
    self._draw_button(self._next_rect, tr("Next"))

  def _handle_mouse_release(self, mouse_pos) -> None:
    if rl.check_collision_point_rec(mouse_pos, self._close_rect):
      self.close()
      gui_app.pop_widget()
      return
    for row, index in self._route_rects:
      if rl.check_collision_point_rec(mouse_pos, row):
        self._select_route(index)
        return
    if self._routes and rl.check_collision_point_rec(mouse_pos, self._prev_rect):
      self._select_route(self._selected + 1)
    elif self._routes and rl.check_collision_point_rec(mouse_pos, self._next_rect):
      self._select_route(self._selected - 1)
    elif self._texture is not None and rl.check_collision_point_rec(mouse_pos, self._play_rect):
      self._paused = not self._paused
      if self._paused:
        self._resume_event.clear()
      else:
        self._resume_event.set()