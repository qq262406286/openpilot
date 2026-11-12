"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from __future__ import annotations

import time

import pyray as rl
from openpilot.selfdrive.ui.layouts.home import HomeLayout, HomeLayoutState, REFRESH_INTERVAL
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import gui_app, FontWeight
from openpilot.system.ui.lib.text_measure import measure_text_cached

BG = rl.Color(4, 5, 7, 255)
PRIMARY = rl.Color(248, 249, 251, 255)
MUTED = rl.Color(130, 137, 150, 255)
DIM = rl.Color(73, 80, 92, 255)
LINE = rl.Color(255, 255, 255, 24)
GOOD = rl.Color(220, 225, 233, 255)
WARN = rl.Color(225, 184, 67, 255)
DANGER = rl.Color(205, 55, 69, 255)


class HomeLayoutSP(HomeLayout):
  def __init__(self):
    super().__init__()
    self._logo_small = gui_app.texture("../../sunnypilot/selfdrive/assets/logo.png", 56, 56)
    self._logo_bg = gui_app.texture("../../sunnypilot/selfdrive/assets/logo.png", 920, 920)

  def _render(self, rect: rl.Rectangle):
    now = time.monotonic()
    if now - self.last_refresh >= REFRESH_INTERVAL:
      self._refresh()
      self.last_refresh = now

    if self.current_state == HomeLayoutState.HOME:
      self._render_home_content()
    elif self.current_state == HomeLayoutState.UPDATE:
      self.update_alert.render(self.content_rect)
    elif self.current_state == HomeLayoutState.ALERTS:
      self.offroad_alert.render(self.content_rect)

  def _draw_text(self, text: str, x: float, y: float, size: int, color: rl.Color = PRIMARY,
                 weight: FontWeight = FontWeight.NORMAL) -> None:
    rl.draw_text_ex(gui_app.font(weight), text, rl.Vector2(int(x), int(y)), size, 0, color)

  def _device_state(self):
    try:
      return ui_state.sm["deviceState"]
    except Exception:
      return None

  def _egpu_status(self) -> str:
    state = ui_state.chestnut_state.value
    return {
      "active": "推理中",
      "ready": "已连接",
      "loading": "加载中",
      "failed": "异常",
    }.get(state, "未连接")

  def _draw_chip(self, right: float, y: float, text: str, dot_color: rl.Color | None = None) -> rl.Rectangle:
    font = gui_app.font(FontWeight.MEDIUM)
    text_w = measure_text_cached(font, text, 18).x
    width = text_w + (58 if dot_color is not None else 42)
    rect = rl.Rectangle(right - width, y, width, 48)
    rl.draw_rectangle_rounded(rect, 0.3, 10, rl.Color(255, 255, 255, 8))
    rl.draw_rectangle_rounded_lines_ex(rect, 0.3, 10, 1.0, LINE)
    if dot_color is not None:
      rl.draw_circle(int(rect.x + 21), int(rect.y + 24), 5, dot_color)
    rl.draw_text_ex(font, text, rl.Vector2(int(rect.x + (34 if dot_color is not None else 21)), int(rect.y + 13)),
                    18, 0, PRIMARY)
    return rect

  def _draw_watermark(self, rect: rl.Rectangle) -> None:
    x = rect.x + rect.width - self._logo_bg.width * 0.82
    y = rect.y + (rect.height - self._logo_bg.height) / 2
    rl.draw_texture_ex(self._logo_bg, rl.Vector2(int(x), int(y)), 0, 1, rl.Color(255, 255, 255, 18))

  def _draw_grid(self, rect: rl.Rectangle) -> None:
    step = 82
    grid_color = rl.Color(255, 255, 255, 7)
    x = rect.x + step
    while x < rect.x + rect.width:
      rl.draw_line_ex(rl.Vector2(x, rect.y), rl.Vector2(x, rect.y + rect.height), 1, grid_color)
      x += step
    y = rect.y + step
    while y < rect.y + rect.height:
      rl.draw_line_ex(rl.Vector2(rect.x, y), rl.Vector2(rect.x + rect.width, y), 1, grid_color)
      y += step

  def _render_home_content(self) -> None:
    rect = self.content_rect
    rl.draw_rectangle_rec(rect, BG)
    self._draw_grid(rect)
    self._draw_watermark(rect)

    ds = self._device_state()
    panda_raw = getattr(ui_state.panda_type, "raw", ui_state.panda_type)
    panda_ok = bool(panda_raw)
    gps_ok = (ui_state.sm.seen["gpsLocationExternal"] and ui_state.sm.valid["gpsLocationExternal"]) or \
             (ui_state.sm.seen["gpsLocation"] and ui_state.sm.valid["gpsLocation"])
    wide_ok = ui_state.sm.seen["wideRoadCameraState"] and ui_state.sm.valid["wideRoadCameraState"]
    fingerprint = ui_state.CP.carFingerprint if ui_state.CP is not None else "UNKNOWN"

    # Brand
    rl.draw_texture_ex(self._logo_small, rl.Vector2(int(rect.x + 48), int(rect.y + 36)), 0, 1, PRIMARY)
    self._draw_text("openpilot", rect.x + 118, rect.y + 34, 36, PRIMARY, FontWeight.BOLD)
    self._draw_text("MR.ONE C3XL", rect.x + 306, rect.y + 45, 15, DIM, FontWeight.BOLD)

    # Top-right status
    right = rect.x + rect.width - 48
    update_text = "发现更新" if self.update_available else "已是最新版本"
    update_rect = self._draw_chip(right, rect.y + 43, update_text)
    if self.update_available:
      self.update_notif_rect = update_rect
    right = update_rect.x - 12
    system_text = "系统正常" if self.alert_count == 0 else f"{self.alert_count} 个告警"
    system_rect = self._draw_chip(right, rect.y + 43, system_text,
                                  GOOD if self.alert_count == 0 else DANGER)
    if self.alert_count > 0:
      self.alert_notif_rect = system_rect

    # Clock and readiness
    now = time.localtime()
    weekdays = ("周一", "周二", "周三", "周四", "周五", "周六", "周日")
    clock_x = rect.x + 52
    clock_y = rect.y + 168
    self._draw_text(time.strftime("%H:%M", now), clock_x, clock_y, 128, PRIMARY, FontWeight.NORMAL)
    self._draw_text(f"{time.strftime('%m月%d日', now)} · {weekdays[now.tm_wday]}", clock_x, clock_y + 145,
                    25, MUTED)
    rl.draw_rectangle_rounded(rl.Rectangle(clock_x, clock_y + 216, 86, 3), 0.5, 8, rl.Color(48, 105, 210, 255))

    ready_y = clock_y + 275
    rl.draw_circle(int(clock_x + 10), int(ready_y + 38), 10, GOOD if panda_ok else WARN)
    self._draw_text("车辆已就绪" if panda_ok else "系统待连接", clock_x + 38, ready_y, 66, PRIMARY, FontWeight.BOLD)
    self._draw_text("车辆点火后自动进入驾驶状态" if panda_ok else "请检查 Panda、供电和车辆连接",
                    clock_x + 40, ready_y + 83, 27, MUTED)

    # Bottom status row
    bottom_y = rect.y + rect.height - 152
    rl.draw_line_ex(rl.Vector2(rect.x + 52, bottom_y), rl.Vector2(rect.x + rect.width - 52, bottom_y), 1, LINE)
    items = [
      ("车型指纹", fingerprint, GOOD),
      ("相机", "相机正常" if wide_ok else "相机待机", GOOD if wide_ok else WARN),
      ("eGPU", self._egpu_status(), GOOD),
      ("GPS", "已定位" if gps_ok else "搜索中", GOOD if gps_ok else WARN),
    ]
    item_w = (rect.width - 104) / len(items)
    for i, (label, value, color) in enumerate(items):
      ix = rect.x + 52 + i * item_w
      if i:
        rl.draw_line_ex(rl.Vector2(ix, bottom_y + 28), rl.Vector2(ix, bottom_y + 100), 1, LINE)
      rl.draw_rectangle_rounded(rl.Rectangle(ix + (18 if i else 0), bottom_y + 35, 7, 42), 0.5, 8,
                                rl.Color(255, 255, 255, 210) if color == GOOD else color)
      self._draw_text(label, ix + (42 if i else 25), bottom_y + 31, 17, DIM, FontWeight.BOLD)
      self._draw_text(value, ix + (42 if i else 25), bottom_y + 62, 28, PRIMARY if color == GOOD else color,
                      FontWeight.SEMI_BOLD)
