import omni.ui as ui
from omni.ui import color as cl

import sys as _sys
_SCREENSHOT = "--screenshot" in _sys.argv
WIDTH = 700
HEIGHT = 1000 if _SCREENSHOT else 900
ui.init("ovui Showcase", width=WIDTH, height=HEIGHT)

# ---------------------------------------------------------------------------
# Color palette
# ---------------------------------------------------------------------------
ORANGE    = ui.color("#BB6620")
ORANGE_HI = ui.color("#DD8833")
BLUE      = ui.color("#3366CC")
BLUE_HI   = ui.color("#4477DD")
GREEN     = ui.color("#22AA55")
GREEN_HI  = ui.color("#33BB66")
RED       = ui.color("#CC3333")
RED_HI    = ui.color("#DD4444")
TEAL      = ui.color("#33AAAA")
MAGENTA   = ui.color("#BB2266")
BG_DARK   = ui.color("#1A1A1A")
BG_MID    = ui.color("#222222")
BG_LIGHT  = ui.color("#2D2D2D")
TEXT      = ui.color("#D0D0D0")
TEXT_DIM  = ui.color("#808080")
BORDER    = ui.color("#383838")


win = ui.Window(
    "ovui Showcase", width=WIDTH, height=HEIGHT,
    flags=ui.WINDOW_FLAGS_NO_SCROLLBAR
        | ui.WINDOW_FLAGS_NO_TITLE_BAR
        | ui.WINDOW_FLAGS_NO_RESIZE
        | ui.WINDOW_FLAGS_NO_MOVE,
    position_x=0, position_y=0,
    fill_app_window=not _SCREENSHOT,
)
win.frame.set_style({"Window": {"background_color": BG_DARK, "border_color": 0x0, "border_radius": 0}})

ui.run()
