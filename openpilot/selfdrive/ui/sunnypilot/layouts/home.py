"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from __future__ import annotations
import os
import time

import pyray as rl
from openpilot.selfdrive.ui.layouts.home import HomeLayout, HomeLayoutState, HEAD_BUTTON_FONT_SIZE, SPACING
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import gui_app, FontWeight, TextAlignment
from openpilot.system.ui.lib.text_measure import measure_text_cached
from openpilot.system.ui.lib.multilang import tr, trn
from openpilot.system.ui.widgets.label import gui_label

BRAND_FONT_SIZE = 48
BRAND_DESC_SPACING = 12

HOME_BG = rl.Color(7, 10, 15, 255)
CARD_BG = rl.Color(17, 23, 33, 255)
CARD_BG_ALT = rl.Color(12, 18, 26, 255)
CARD_BORDER = rl.Color(255, 255, 255, 18)
TEXT_PRIMARY = rl.Color(246, 248, 252, 255)
TEXT_MUTED = rl.Color(128, 141, 160, 255)
TEXT_DIM = rl.Color(92, 105, 124, 255)
ACCENT = rl.Color(55, 132, 255, 255)
GOOD = rl.Color(65, 215, 164, 255)
WARN = rl.Color(255, 180, 75, 255)
DANGER = rl.Color(236, 73, 86, 255)


class HomeLayoutSP(HomeLayout):
  def _draw_header_chip(self, right: float, text: str, color: rl.Color, dot: rl.Color | None = None) -> rl.Rectangle:
    font = gui_app.font(FontWeight.SEMI_BOLD)
    text_w = measure_text_cached(font, text, 16).x
    width = text_w + (58 if dot is not None else 40)
    rect = rl.Rectangle(right - width, self.header_rect.y + 16, width, 48)
    rl.draw_rectangle_rounded(rect, 0.32, 10, rl.Color(255, 255, 255, 10))
    rl.draw_rectangle_rounded_lines_ex(rect, 0.32, 10, 1.0, rl.Color(255, 255, 255, 18))
    text_x = rect.x + (34 if dot is not None else 20)
    if dot is not None:
      rl.draw_circle(int(rect.x + 20), int(rect.y + 24), 5, dot)
    rl.draw_text_ex(font, text, rl.Vector2(int(text_x), int(rect.y + 14)), 16, 0, color)
    return rect

  def _render_header(self):
    self._draw_text("准备出发", self.header_rect.x, self.header_rect.y - 3, 42, TEXT_PRIMARY, FontWeight.BOLD)
    self._draw_text("车辆已熄火 · 系统待机 · 点火后自动进入驾驶状态", self.header_rect.x, self.header_rect.y + 52,
                    17, TEXT_MUTED)

    ds = self._device_state()
    gps_ok = (ui_state.sm.seen["gpsLocationExternal"] and ui_state.sm.valid["gpsLocationExternal"]) or \
             (ui_state.sm.seen["gpsLocation"] and ui_state.sm.valid["gpsLocation"])
    right = self.header_rect.x + self.header_rect.width
    version_text = "发现更新" if self.update_available else "已是最新版本"
    version_rect = self._draw_header_chip(right, version_text, rl.Color(200, 215, 245, 255))
    if self.update_available:
      self.update_notif_rect = version_rect
    right = version_rect.x - 12
    storage_text = f"存储 {int(ds.freeSpacePercent)}%" if ds is not None else "存储 --"
    storage_rect = self._draw_header_chip(right, storage_text, rl.Color(190, 202, 220, 255))
    right = storage_rect.x - 12
    gps_rect = self._draw_header_chip(right, "GPS 已定位" if gps_ok else "GPS 搜索中",
                                      GOOD if gps_ok else WARN, GOOD if gps_ok else WARN)
    right = gps_rect.x - 12
    system_rect = self._draw_header_chip(right, "系统正常" if self.alert_count == 0 else f"{self.alert_count} 个告警",
                                         TEXT_PRIMARY, GOOD if self.alert_count == 0 else DANGER)
    if self.alert_count > 0:
      self.alert_notif_rect = system_rect

  def _device_state(self):
    try:
      return ui_state.sm["deviceState"]
    except Exception:
      return None

  def _draw_card(self, rect: rl.Rectangle, fill: rl.Color = CARD_BG) -> None:
    rl.draw_rectangle_rounded(rect, 0.035, 12, fill)
    rl.draw_rectangle_rounded_lines_ex(rect, 0.035, 12, 1.0, CARD_BORDER)

  def _draw_text(self, text: str, x: float, y: float, size: int, color: rl.Color = TEXT_PRIMARY,
                 weight: FontWeight = FontWeight.NORMAL) -> None:
    rl.draw_text_ex(gui_app.font(weight), text, rl.Vector2(int(x), int(y)), size, 0, color)

  def _draw_dot(self, x: float, y: float, color: rl.Color, radius: float = 5.0) -> None:
    rl.draw_circle(int(x), int(y), radius, color)

  def _network_name(self) -> str:
    ds = self._device_state()
    if ds is None:
      return "--"
    raw = str(ds.networkType).lower()
    return {
      "wifi": "Wi-Fi",
      "ethernet": "ETH",
      "cell2g": "2G",
      "cell3g": "3G",
      "cell4g": "LTE",
      "cell5g": "5G",
    }.get(raw, raw.upper() if raw else "--")

  def _egpu_status(self) -> tuple[str, rl.Color]:
    state = ui_state.chestnut_state.value
    if state == "active":
      return "推理中", GOOD
    if state == "ready":
      return "已连接", GOOD
    if state == "loading":
      return "加载中", WARN
    if state == "failed":
      return "异常", DANGER
    return "未连接", TEXT_MUTED

  def _recent_record_text(self) -> str:
    now = time.monotonic()
    if now - getattr(self, "_recent_record_refresh", 0.0) < 10.0:
      return getattr(self, "_recent_record_text_cache", "暂无记录")
    self._recent_record_refresh = now
    text = "暂无记录"
    try:
      root = "/data/media/0/realdata"
      entries = [os.path.join(root, name) for name in os.listdir(root)]
      dirs = [path for path in entries if os.path.isdir(path)]
      if dirs:
        latest = max(dirs, key=os.path.getmtime)
        text = time.strftime("%m-%d  %H:%M", time.localtime(os.path.getmtime(latest)))
    except Exception:
      pass
    self._recent_record_text_cache = text
    return text

  def _draw_tile_icon(self, kind: str, rect: rl.Rectangle, color: rl.Color) -> None:
    cx, cy = rect.x + rect.width / 2, rect.y + rect.height / 2
    if kind == "nav":
      rl.draw_line_ex(rl.Vector2(cx - 18, cy + 16), rl.Vector2(cx + 18, cy - 18), 3.5, color)
      rl.draw_line_ex(rl.Vector2(cx + 18, cy - 18), rl.Vector2(cx + 2, cy + 1), 3.5, color)
      rl.draw_line_ex(rl.Vector2(cx + 2, cy + 1), rl.Vector2(cx - 18, cy + 16), 3.5, color)
    elif kind == "camera":
      rl.draw_rectangle_rounded(rl.Rectangle(cx - 21, cy - 14, 42, 30), 0.18, 8, color)
      rl.draw_circle(int(cx), int(cy + 1), 9, HOME_BG)
      rl.draw_ring(rl.Vector2(int(cx), int(cy + 1)), 7, 10, 0, 360, 24, color)
      rl.draw_line_ex(rl.Vector2(cx - 12, cy - 14), rl.Vector2(cx - 6, cy - 23), 3, color)
      rl.draw_line_ex(rl.Vector2(cx - 6, cy - 23), rl.Vector2(cx + 8, cy - 23), 3, color)
    elif kind == "vehicle":
      rl.draw_line_ex(rl.Vector2(cx - 19, cy + 4), rl.Vector2(cx - 14, cy - 13), 3, color)
      rl.draw_line_ex(rl.Vector2(cx - 14, cy - 13), rl.Vector2(cx + 14, cy - 13), 3, color)
      rl.draw_line_ex(rl.Vector2(cx + 14, cy - 13), rl.Vector2(cx + 20, cy + 4), 3, color)
      rl.draw_line_ex(rl.Vector2(cx - 22, cy + 4), rl.Vector2(cx + 22, cy + 4), 3, color)
      rl.draw_line_ex(rl.Vector2(cx - 22, cy + 4), rl.Vector2(cx - 22, cy + 16), 3, color)
      rl.draw_line_ex(rl.Vector2(cx + 22, cy + 4), rl.Vector2(cx + 22, cy + 16), 3, color)
      rl.draw_circle(int(cx - 13), int(cy + 18), 6, color)
      rl.draw_circle(int(cx + 13), int(cy + 18), 6, color)
    elif kind == "egpu":
      rl.draw_rectangle_rounded(rl.Rectangle(cx - 18, cy - 18, 36, 36), 0.18, 8, color)
      rl.draw_rectangle_rounded_lines_ex(rl.Rectangle(cx - 10, cy - 10, 20, 20), 0.12, 6, 2, HOME_BG)
      for offset in (-10, 0, 10):
        rl.draw_line_ex(rl.Vector2(cx + offset, cy - 24), rl.Vector2(cx + offset, cy - 18), 2, color)
        rl.draw_line_ex(rl.Vector2(cx + offset, cy + 18), rl.Vector2(cx + offset, cy + 24), 2, color)
        rl.draw_line_ex(rl.Vector2(cx - 24, cy + offset), rl.Vector2(cx - 18, cy + offset), 2, color)
        rl.draw_line_ex(rl.Vector2(cx + 18, cy + offset), rl.Vector2(cx + 24, cy + offset), 2, color)

  def _render_home_content(self) -> None:
    c = self.content_rect
    rl.draw_rectangle_rec(c, HOME_BG)

    pad = 8
    gap = 20
    x = c.x + pad
    y = c.y + pad
    width = c.width - pad * 2
    height = c.height - pad * 2
    left_w = int(width * 0.57)
    right_w = width - left_w - gap

    left = rl.Rectangle(x, y, left_w, height)
    right = rl.Rectangle(x + left_w + gap, y, right_w, height)
    tile_gap = 16
    tile_w = (left.width - tile_gap) / 2
    tile_h = (left.height - tile_gap) / 2

    ds = self._device_state()
    panda_type_raw = getattr(ui_state.panda_type, "raw", ui_state.panda_type)
    panda_ok = bool(panda_type_raw)
    wide_ok = ui_state.sm.seen["wideRoadCameraState"] and ui_state.sm.valid["wideRoadCameraState"]
    gps_ok = (ui_state.sm.seen["gpsLocationExternal"] and ui_state.sm.valid["gpsLocationExternal"]) or \
             (ui_state.sm.seen["gpsLocation"] and ui_state.sm.valid["gpsLocation"])
    npu_text, npu_color = self._egpu_status()
    model = ui_state.CP.carFingerprint.replace("_", " ").title() if ui_state.CP is not None else "未识别车型"

    tiles = [
      ("导航", "NAVIGATION", "nav", "等待手机目的地\n路线和地图由手机发送", "手机导航待命", ACCENT),
      ("相机", "CAMERA", "camera", "广角相机在线\n前视与舱内相机正常", "画面正常" if wide_ok else "画面待机",
       GOOD if wide_ok else TEXT_MUTED),
      ("车辆", "VEHICLE", "vehicle", f"{model}\nPanda 在线 · CAN 正常" if panda_ok else f"{model}\nPanda 未连接",
       "车辆已就绪" if panda_ok else "车辆待连接", GOOD if panda_ok else DANGER),
      ("eGPU", "eGPU", "egpu", "外接显卡算力已连接\n等待车辆点火后工作" if npu_text == "已连接" else "等待外接 eGPU\n检查 USB 连接",
       npu_text, npu_color),
    ]

    for i, (title, category, icon_kind, value, subtitle, color) in enumerate(tiles):
      col, row = i % 2, i // 2
      r = rl.Rectangle(left.x + col * (tile_w + tile_gap), left.y + row * (tile_h + tile_gap), tile_w, tile_h)
      self._draw_card(r, CARD_BG_ALT)
      icon_rect = rl.Rectangle(r.x + 30, r.y + 28, 80, 80)
      rl.draw_rectangle_rounded(icon_rect, 0.28, 12, rl.Color(255, 255, 255, 10))
      self._draw_tile_icon(icon_kind, icon_rect, color)
      self._draw_text(category, r.x + 128, r.y + 54, 14, TEXT_DIM, FontWeight.BOLD)
      self._draw_text(title, r.x + 30, r.y + 127, 42, TEXT_PRIMARY, FontWeight.BOLD)
      for line_idx, line in enumerate(value.split("\n")):
        self._draw_text(line, r.x + 30, r.y + 190 + line_idx * 29, 22, TEXT_MUTED)
      self._draw_dot(r.x + 35, r.y + r.height - 36, color, 6)
      self._draw_text(subtitle, r.x + 50, r.y + r.height - 47, 17, color, FontWeight.SEMI_BOLD)

    # Right navigation panel
    self._draw_card(right, rl.Color(10, 24, 30, 255))
    rl.draw_rectangle_rounded(right, 0.035, 12, rl.Color(9, 23, 29, 255))
    rl.draw_rectangle_rounded_lines_ex(right, 0.035, 12, 1.0, CARD_BORDER)
    rl.draw_line_ex(rl.Vector2(right.x - 20, right.y + 180), rl.Vector2(right.x + right.width * 0.72, right.y - 30),
                    7, rl.Color(35, 52, 62, 255))
    rl.draw_line_ex(rl.Vector2(right.x + 50, right.y + right.height), rl.Vector2(right.x + right.width * 0.78, right.y + 72),
                    7, rl.Color(35, 52, 62, 255))
    rl.draw_line_ex(rl.Vector2(right.x + right.width * 0.82, right.y - 20), rl.Vector2(right.x + right.width * 0.48, right.y + right.height),
                    7, rl.Color(35, 52, 62, 255))

    route_start = rl.Vector2(right.x + 86, right.y + right.height - 120)
    route_mid = rl.Vector2(right.x + right.width * 0.48, right.y + right.height * 0.57)
    route_end = rl.Vector2(right.x + right.width - 90, right.y + 100)
    rl.draw_line_ex(route_start, route_mid, 8, rl.Color(46, 182, 232, 45))
    rl.draw_line_ex(route_mid, route_end, 8, rl.Color(46, 182, 232, 45))
    rl.draw_line_ex(route_start, route_mid, 3, rl.Color(92, 210, 255, 255))
    rl.draw_line_ex(route_mid, route_end, 3, rl.Color(92, 210, 255, 255))
    self._draw_dot(route_start.x, route_start.y, ACCENT, 11)
    self._draw_dot(route_end.x, route_end.y, GOOD, 11)

    self._draw_text("手机导航", right.x + 34, right.y + 30, 38, TEXT_PRIMARY, FontWeight.BOLD)
    nav_state = "已设置目的地" if ui_state.nav_destination_set else ("等待手机目的地" if ui_state.navigation_enabled else "导航未启用")
    self._draw_text(nav_state, right.x + 34, right.y + 82, 22, TEXT_MUTED)
    now = time.localtime()
    clock = time.strftime("%H:%M", now)
    clock_w = measure_text_cached(gui_app.font(FontWeight.SEMI_BOLD), clock, 48).x
    self._draw_text(clock, right.x + right.width - 34 - clock_w, right.y + 25, 48, TEXT_PRIMARY, FontWeight.SEMI_BOLD)

    panel = rl.Rectangle(right.x + 30, right.y + right.height - 132, right.width - 60, 102)
    rl.draw_rectangle_rounded(panel, 0.18, 8, rl.Color(5, 11, 15, 220))
    self._draw_text("目的地和路线由手机端发送", panel.x + 21, panel.y + 18, 21, TEXT_MUTED)
    self._draw_text("广角相机在线" if wide_ok else "广角相机待机", panel.x + 21, panel.y + 55, 25,
                    GOOD if wide_ok else TEXT_MUTED, FontWeight.SEMI_BOLD)
