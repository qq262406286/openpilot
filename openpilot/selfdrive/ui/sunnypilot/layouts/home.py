"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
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
  def _render_header(self):
    font = gui_app.font(FontWeight.MEDIUM)

    version_text_width = self.header_rect.width

    if self.update_available:
      version_text_width -= self.update_notif_rect.width

      highlight_color = rl.Color(75, 95, 255, 255) if self.current_state == HomeLayoutState.UPDATE else rl.Color(54, 77, 239, 255)
      rl.draw_rectangle_rounded(self.update_notif_rect, 0.3, 10, highlight_color)

      text = tr("UPDATE")
      text_size = measure_text_cached(font, text, HEAD_BUTTON_FONT_SIZE)
      text_x = self.update_notif_rect.x + (self.update_notif_rect.width - text_size.x) // 2
      text_y = self.update_notif_rect.y + (self.update_notif_rect.height - text_size.y) // 2
      rl.draw_text_ex(font, text, rl.Vector2(int(text_x), int(text_y)), HEAD_BUTTON_FONT_SIZE, 0, rl.WHITE)

    if self.alert_count > 0:
      version_text_width -= self.alert_notif_rect.width

      highlight_color = rl.Color(255, 70, 70, 255) if self.current_state == HomeLayoutState.ALERTS else rl.Color(226, 44, 44, 255)
      rl.draw_rectangle_rounded(self.alert_notif_rect, 0.3, 10, highlight_color)

      alert_text = trn("{} ALERT", "{} ALERTS", self.alert_count).format(self.alert_count)
      text_size = measure_text_cached(font, alert_text, HEAD_BUTTON_FONT_SIZE)
      text_x = self.alert_notif_rect.x + (self.alert_notif_rect.width - text_size.x) // 2
      text_y = self.alert_notif_rect.y + (self.alert_notif_rect.height - text_size.y) // 2
      rl.draw_text_ex(font, alert_text, rl.Vector2(int(text_x), int(text_y)), HEAD_BUTTON_FONT_SIZE, 0, rl.WHITE)

    if self.update_available or self.alert_count > 0:
      version_text_width -= SPACING * 1.5

    version_right = self.header_rect.x + self.header_rect.width
    version_left = version_right - version_text_width

    description = self.params.get("UpdaterCurrentDescription") or ""

    if description:
      desc_size = measure_text_cached(gui_app.font(FontWeight.NORMAL), description, BRAND_FONT_SIZE)
      desc_rect = rl.Rectangle(version_right - desc_size.x, self.header_rect.y, desc_size.x, self.header_rect.height)
      gui_label(desc_rect, description, BRAND_FONT_SIZE, rl.WHITE, alignment=TextAlignment.RIGHT)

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

  def _npu_status(self) -> tuple[str, rl.Color]:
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
    npu_text, npu_color = self._npu_status()
    model = ui_state.CP.carFingerprint.replace("_", " ").title() if ui_state.CP is not None else "未识别车型"

    tiles = [
      ("车辆", model, "Panda 在线" if panda_ok else "Panda 未连接", GOOD if panda_ok else DANGER),
      ("手机 NPU", npu_text, "外接推理算力" if npu_text == "已连接" else "等待手机连接", npu_color),
      ("最近记录", self._recent_record_text(), "保存在本机", TEXT_MUTED),
      ("连接", self._network_name(), "GPS 已定位" if gps_ok else "GPS 搜索中", GOOD if gps_ok else WARN),
    ]

    for i, (title, value, subtitle, color) in enumerate(tiles):
      col, row = i % 2, i // 2
      r = rl.Rectangle(left.x + col * (tile_w + tile_gap), left.y + row * (tile_h + tile_gap), tile_w, tile_h)
      self._draw_card(r, CARD_BG_ALT)
      self._draw_text(title, r.x + 30, r.y + 28, 24, TEXT_DIM, FontWeight.BOLD)
      self._draw_dot(r.x + 38, r.y + 103, color, 8)
      self._draw_text(value, r.x + 58, r.y + 75, 34, TEXT_PRIMARY, FontWeight.SEMI_BOLD)
      self._draw_text(subtitle, r.x + 30, r.y + 137, 19, color if color != TEXT_MUTED else TEXT_MUTED,
                      FontWeight.SEMI_BOLD)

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
