# The way a picture gets to the screen, checked on a computer

- panel_test.c runs the real main/display.c against a model of the screen chip, with a thread for each task: whatever LVGL or display_paint draws, at every angle, must be on the glass to the last pixel, and only one task may use the wire at a time. Build it with stub/ first on the include path, then main/, core/, LVGL and its library; run it as ./t SEED DELAY_US. It must say 0 wrong pixels.
- saw_blade.py works out what the eye sees of a growing circle while the screen shows 60 pictures a second and new ones are written into it: up to 1.1.424 in nine strips side by side, since 1.1.425 whole.
