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

    pad = 4
    gap = 14
    dock_h = min(112, max(82, int(c.height * 0.13)))
    usable_h = c.height - dock_h - gap * 2
    top_h = int(usable_h * 0.47)
    mid_h = usable_h - top_h

    x = c.x + pad
    y = c.y + pad
    width = c.width - pad * 2
    ready_w = int(width * 0.62)
    nav_w = width - ready_w - gap

    ready = rl.Rectangle(x, y, ready_w, top_h)
    nav = rl.Rectangle(x + ready_w + gap, y, nav_w, top_h)

    mid_y = y + top_h + gap
    card_w = (width - gap * 2) / 3
    recent = rl.Rectangle(x, mid_y, card_w, mid_h)
    vehicle = rl.Rectangle(x + card_w + gap, mid_y, card_w, mid_h)
    connected = rl.Rectangle(x + (card_w + gap) * 2, mid_y, card_w, mid_h)

    dock = rl.Rectangle(x, c.y + c.height - dock_h - pad, width, dock_h)

    ds = self._device_state()
    panda_type_raw = getattr(ui_state.panda_type, "raw", ui_state.panda_type)
    panda_ok = bool(panda_type_raw)
    wide_ok = ui_state.sm.seen["wideRoadCameraState"] and ui_state.sm.valid["wideRoadCameraState"]
    gps_ok = (ui_state.sm.seen["gpsLocationExternal"] and ui_state.sm.valid["gpsLocationExternal"]) or \
             (ui_state.sm.seen["gpsLocation"] and ui_state.sm.valid["gpsLocation"])
    npu_text, npu_color = self._npu_status()
    system_ok = panda_ok and self.alert_count == 0

    # Main readiness card
    self._draw_card(ready)
    self._draw_text("DRIVING READINESS", ready.x + 28, ready.y + 24, 13, TEXT_DIM, FontWeight.BOLD)
    self._draw_dot(ready.x + 33, ready.y + 71, GOOD if panda_ok else WARN, 7)
    self._draw_text("车辆已就绪" if panda_ok else "系统待连接", ready.x + 50, ready.y + 46, 40,
                    TEXT_PRIMARY, FontWeight.BOLD)
    self._draw_text("核心模块在线，车辆点火后自动进入驾驶状态" if panda_ok else "请检查 Panda、车辆连接和供电状态",
                    ready.x + 30, ready.y + 101, 16, TEXT_MUTED)

    now = time.localtime()
    weekdays = ("周一", "周二", "周三", "周四", "周五", "周六", "周日")
    self._draw_text(time.strftime("%H:%M", now), ready.x + ready.width - 158, ready.y + 26, 48,
                    TEXT_PRIMARY, FontWeight.SEMI_BOLD)
    self._draw_text(f"{time.strftime('%m月%d日', now)} {weekdays[now.tm_wday]}", ready.x + ready.width - 160,
                    ready.y + 82, 14, TEXT_MUTED)

    pill_y = ready.y + ready.height - 116
    pill_gap = 10
    pill_w = (ready.width - 56 - pill_gap * 3) / 4
    pills = [
      ("PANDA", "已连接" if panda_ok else "未连接", GOOD if panda_ok else DANGER),
      ("三路相机", "画面正常" if wide_ok else "待机", GOOD if wide_ok else TEXT_MUTED),
      ("GPS", "已定位" if gps_ok else "搜索中", GOOD if gps_ok else WARN),
      ("手机 NPU", npu_text, npu_color),
    ]
    for i, (label, value, color) in enumerate(pills):
      r = rl.Rectangle(ready.x + 28 + i * (pill_w + pill_gap), pill_y, pill_w, 65)
      rl.draw_rectangle_rounded(r, 0.22, 8, rl.Color(255, 255, 255, 8))
      rl.draw_rectangle_rounded_lines_ex(r, 0.22, 8, 1.0, rl.Color(255, 255, 255, 15))
      self._draw_text(label, r.x + 13, r.y + 11, 11, TEXT_DIM, FontWeight.BOLD)
      self._draw_dot(r.x + 18, r.y + 45, color, 4.5)
      self._draw_text(value, r.x + 31, r.y + 34, 15, color, FontWeight.SEMI_BOLD)

    self._draw_text("系统状态正常，无需手动启动" if system_ok else "存在需要检查的项目", ready.x + 30,
                    ready.y + ready.height - 28, 13, GOOD if system_ok else WARN)

    # Navigation card
    self._draw_card(nav, rl.Color(11, 25, 31, 255))
    rl.draw_rectangle_rounded(nav, 0.035, 12, rl.Color(9, 25, 31, 255))
    rl.draw_line_ex(rl.Vector2(nav.x - 20, nav.y + 100), rl.Vector2(nav.x + nav.width * 0.72, nav.y - 20),
                    4, rl.Color(34, 48, 57, 255))
    rl.draw_line_ex(rl.Vector2(nav.x + 30, nav.y + nav.height), rl.Vector2(nav.x + nav.width * 0.72, nav.y + 48),
                    4, rl.Color(34, 48, 57, 255))
    rl.draw_line_ex(rl.Vector2(nav.x + nav.width * 0.78, nav.y - 10), rl.Vector2(nav.x + nav.width * 0.50, nav.y + nav.height),
                    4, rl.Color(34, 48, 57, 255))
    route_start = rl.Vector2(nav.x + 68, nav.y + nav.height - 72)
    route_end = rl.Vector2(nav.x + nav.width - 72, nav.y + 60)
    mid_route = rl.Vector2(nav.x + nav.width * 0.42, nav.y + nav.height * 0.58)
    rl.draw_line_ex(route_start, mid_route, 5, rl.Color(46, 182, 232, 48))
    rl.draw_line_ex(mid_route, route_end, 5, rl.Color(46, 182, 232, 48))
    rl.draw_line_ex(route_start, mid_route, 2, rl.Color(92, 210, 255, 255))
    rl.draw_line_ex(mid_route, route_end, 2, rl.Color(92, 210, 255, 255))
    self._draw_dot(route_start.x, route_start.y, ACCENT, 7)
    self._draw_dot(route_end.x, route_end.y, GOOD, 7)

    search = rl.Rectangle(nav.x + 18, nav.y + 18, nav.width - 36, 54)
    rl.draw_rectangle_rounded(search, 0.22, 8, rl.Color(7, 12, 17, 215))
    rl.draw_rectangle_rounded_lines_ex(search, 0.22, 8, 1.0, rl.Color(255, 255, 255, 24))
    self._draw_text("导航", search.x + 17, search.y + 16, 15, TEXT_MUTED, FontWeight.BOLD)
    nav_state = "已设置目的地" if ui_state.nav_destination_set else ("等待手机目的地" if ui_state.navigation_enabled else "导航未启用")
    self._draw_text(nav_state, search.x + 68, search.y + 16, 15, TEXT_PRIMARY, FontWeight.SEMI_BOLD)

    nav_label = rl.Rectangle(nav.x + 18, nav.y + nav.height - 88, nav.width - 36, 70)
    rl.draw_rectangle_rounded(nav_label, 0.18, 8, rl.Color(5, 11, 15, 210))
    self._draw_text("手机导航" if ui_state.navigation_enabled else "导航待命", nav_label.x + 14, nav_label.y + 10,
                    17, TEXT_PRIMARY, FontWeight.BOLD)
    self._draw_text("目的地和路线由手机端发送", nav_label.x + 14, nav_label.y + 38, 13, TEXT_MUTED)

    # Recent recording card
    self._draw_card(recent, CARD_BG_ALT)
    self._draw_text("最近记录", recent.x + 22, recent.y + 20, 13, TEXT_DIM, FontWeight.BOLD)
    self._draw_text(self._recent_record_text(), recent.x + 22, recent.y + 56, 29, TEXT_PRIMARY, FontWeight.SEMI_BOLD)
    self._draw_text("行车记录与行程数据保存在本机", recent.x + 22, recent.y + 102, 13, TEXT_MUTED)

    # Vehicle card
    self._draw_card(vehicle, CARD_BG_ALT)
    self._draw_text("车辆状态", vehicle.x + 22, vehicle.y + 20, 13, TEXT_DIM, FontWeight.BOLD)
    model = ui_state.CP.carFingerprint.replace("_", " ").title() if ui_state.CP is not None else "未识别车型"
    self._draw_text(model, vehicle.x + 22, vehicle.y + 55, 21, TEXT_PRIMARY, FontWeight.SEMI_BOLD)
    self._draw_text("Panda  ONLINE" if panda_ok else "Panda  UNKNOWN", vehicle.x + 22, vehicle.y + 96, 14, TEXT_MUTED)
    version = self.params.get("UpdaterCurrentDescription") or "MR.ONE 2026"
    self._draw_text(version, vehicle.x + 22, vehicle.y + 122, 14, TEXT_MUTED)

    # Connectivity card
    self._draw_card(connected, CARD_BG_ALT)
    self._draw_text("连接状态", connected.x + 22, connected.y + 20, 13, TEXT_DIM, FontWeight.BOLD)
    rows = [
      ("网络", self._network_name(), GOOD),
      ("GPS", "已定位" if gps_ok else "搜索中", GOOD if gps_ok else WARN),
      ("手机 NPU", npu_text, npu_color),
      ("相机", "在线" if wide_ok else "待机", GOOD if wide_ok else TEXT_MUTED),
    ]
    for i, (label, value, color) in enumerate(rows):
      ry = connected.y + 52 + i * 30
      self._draw_text(label, connected.x + 22, ry, 14, TEXT_MUTED)
      self._draw_text(value, connected.x + connected.width - 112, ry, 14, color, FontWeight.SEMI_BOLD)

    # Bottom status bar
    self._draw_card(dock, rl.Color(14, 19, 27, 255))
    dock_items = [
      ("网络", self._network_name()),
      ("存储", f"{int(ds.freeSpacePercent)}% 可用" if ds is not None else "--"),
      ("温度", f"{ds.maxTempC:.1f}°C" if ds is not None else "--"),
      ("系统", "正常" if system_ok else "需检查"),
    ]
    item_w = dock.width / len(dock_items)
    for i, (label, value) in enumerate(dock_items):
      ix = dock.x + i * item_w
      if i:
        rl.draw_line_ex(rl.Vector2(ix, dock.y + 20), rl.Vector2(ix, dock.y + dock.height - 20), 1,
                        rl.Color(255, 255, 255, 14))
      label_w = measure_text_cached(gui_app.font(FontWeight.NORMAL), label, 12).x
      value_w = measure_text_cached(gui_app.font(FontWeight.SEMI_BOLD), value, 17).x
      self._draw_text(label, ix + item_w / 2 - label_w / 2, dock.y + 23, 12, TEXT_DIM, FontWeight.BOLD)
      color = GOOD if label != "系统" or system_ok else WARN
      self._draw_text(value, ix + item_w / 2 - value_w / 2, dock.y + 48, 17, color, FontWeight.SEMI_BOLD)
