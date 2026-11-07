#!/usr/bin/env python3
# simple pandad wrapper that updates the panda first
import os
import signal
import time
import subprocess
from pathlib import Path

from panda import Panda, PandaDFU
from openpilot.common.basedir import BASEDIR
from openpilot.common.params import Params, UnknownKeyName
from openpilot.common.hardware import HARDWARE
from openpilot.common.swaglog import cloudlog

PANDA_COLD_BOOT_REQUIRED = "PandaColdBootRequired"
PANDA_COLD_BOOT_REQUIRED_FN = Path("/data/panda_cold_boot_required")


def set_cold_boot_required(required: bool) -> None:
  try:
    Params().put_bool(PANDA_COLD_BOOT_REQUIRED, required, block=True)
  except UnknownKeyName:
    # Compatibility for prebuilt params libraries that do not yet contain the key.
    PANDA_COLD_BOOT_REQUIRED_FN.parent.mkdir(parents=True, exist_ok=True)
    PANDA_COLD_BOOT_REQUIRED_FN.write_text("1" if required else "0", encoding="utf-8")

  if not required:
    try:
      PANDA_COLD_BOOT_REQUIRED_FN.unlink(missing_ok=True)
    except OSError:
      pass


def panda_ready(timeout: float = 15.0) -> bool:
  """Wait for the panda bootstub to hand off to the app and verify firmware."""
  start = time.monotonic()
  bootstub_warned = False
  error_logged = False
  while time.monotonic() - start < timeout:
    try:
      if Panda.wait_for_panda(None, timeout=1):
        with Panda(cli=False) as p:
          if p.bootstub:
            if not bootstub_warned:
              cloudlog.warning(f"panda in bootstub, waiting for app, version {p.get_version()}")
              bootstub_warned = True
          elif not p.up_to_date():
            cloudlog.warning(f"panda firmware out of date, version {p.get_version()}")
            return False
          else:
            cloudlog.warning(f"panda app ready after {time.monotonic() - start:.2f}s")
            set_cold_boot_required(False)
            return True
    except Exception:
      # e.g. SPI protocol mismatch while the MCU is still booting
      if not error_logged:
        cloudlog.exception("pandad.panda_check_failed")
        error_logged = True
    time.sleep(0.1)

  cloudlog.warning(f"no ready panda after {timeout:.1f}s")
  return False


def flash_panda() -> None:
  """Reflash bootstub + app from the ST bootloader. Works from any state the panda can be in."""
  start = time.monotonic()
  cloudlog.warning("flashing panda")
  HARDWARE.recover_internal_panda()
  assert Panda.wait_for_dfu(None, timeout=5), "panda didn't enter DFU"
  with PandaDFU(None) as dfu:
    dfu.recover()

  assert Panda.wait_for_panda(None, timeout=20), "panda didn't boot into bootstub"
  with Panda(cli=False) as p:
    p.flash()
  cloudlog.warning(f"done flashing panda after {time.monotonic() - start:.2f}s")


def main() -> None:
  # signal pandad to close the relay and exit
  def signal_handler(signum, frame):
    cloudlog.info(f"Caught signal {signum}, exiting")
    nonlocal do_exit
    do_exit = True
    if process is not None:
      process.send_signal(signal.SIGINT)

  process = None
  do_exit = False
  signal.signal(signal.SIGINT, signal_handler)

  # check health for lost heartbeat
  try:
    for s in Panda.list():
      with Panda(s) as p:
        health = p.health()
        if p.is_internal() and health["heartbeat_lost"]:
          Params().put_bool("PandaHeartbeatLost", True, block=True)
          cloudlog.event("heartbeat lost", deviceState=health)
  except Exception:
    cloudlog.exception("pandad.uncaught_exception")

  count = 0
  while not do_exit:
    try:
      cloudlog.event("pandad.flash_and_connect", count=count)
      count += 1

      HARDWARE.reset_internal_panda()
      if not panda_ready(timeout=15.0):
        try:
          flash_panda()
          assert panda_ready(timeout=15.0), "panda not ready after flashing"
        except Exception:
          set_cold_boot_required(True)
          raise
        set_cold_boot_required(False)

      # run real pandad
      os.environ['MANAGER_DAEMON'] = 'pandad'
      process = subprocess.Popen(["./pandad"], cwd=os.path.join(BASEDIR, "openpilot/selfdrive/pandad"))
      process.wait()
    except Exception:
      cloudlog.exception("pandad.uncaught_exception")


if __name__ == "__main__":
  main()
