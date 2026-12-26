main/show.c against the web app's js/circle-show.js, on a computer: the same rounds with the same chance, every number at every step, every shape he is drawn with, the light and the two switches.

    node show_test.mjs [steps, 60 a second]

It needs gcc and node, no LVGL (lvgl.h here is a stand-in), and builds in /tmp/show. "doubles" is show.c with doubles in place of floats: nothing may differ. "floats" is show.c as the puck runs it: rounding
moves the clock by a thousandth of a second in a minute, so sooner or later an act begins one step earlier or later than on the web, and from there on chance is dealt out differently.
