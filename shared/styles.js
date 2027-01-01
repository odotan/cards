/* v1.1.378: 
   One list of how the app's parts look, for the app (js/circle.js reads it) and the puck build (its copy step reads the
   JSON between the markers, as with shared/settings.js). New screens take their looks from here. Sizes are in the
   app's units (a 390-wide phone; the puck scales them to its 360 screen). Colours named base_* come from the palette's
   base pair (shared/settings.js has the default pair).
   So a page of ours that
   isn't a screen here (install, signing, what the device shows a phone) has the base pair and nothing else. */
/* SHARED-STYLES-JSON */
window.SHARED_STYLES = {
 "marble": {
  "max_r": 82,
  "min_label_px": 13,
  "state_ink": 0.75,
  "shade": "soft sheen: lighter at upper left, a little darker at the rim",
  "colours": "no two on a screen look alike, none like the screen's own colour"
 },
 "motion": {
  "throw_real": 6.3,
  "throw_hard": 30,
  "throw_max": 17,
  "rest_hop": 0.06,
  "rest_drag": 2.5,
  "still": 0.009,
  "settle_falls": [2, 3],
  "settle_drag": [2.5, 7],
  "break_out": 0.6,
  "out_below": 0.35,
  "out_most_puck": 3,
  "glide_s": 0.45,
  "glide_per_speed": 0.085,
  "glide_max_s": 1.1,
  "glide_by_inertia": [0.5, 0.75, 1, 1.4, 2],
  "nudge": 0.2,
  "note": "How the marbles move, the same on the web app and the puck. Lengths are parts of the circle's radius, so a fall across the circle takes as long on any screen. Gravity works from the moment a marble is let go to when it lies still. The Simulator's Gravity sets it: a fall from rest over the whole height of the circle takes that many seconds, so it is 4 / time squared radii per second squared (picked on his marble test page). Once settling, a pile where nobody moves more than still radii in 0.4 seconds is at rest, so a marble nearly balanced on another doesn't creep for seconds. Everything keeps the pace of the fall, so with a fall of 0.5 seconds marbles settle in 1 to 2. A bounce gives back Elasticity of the height; a bounce that would rise less than rest_hop radii is a rest, and what rests loses rest_drag of its speed each fall time, settle_drag more once settle_falls fall times have gone by. At Elasticity 1 nothing is lost: no rest, no drag, no settling. A throw keeps the finger's own speed up to throw_real radii a second; faster ones are held back more and more, so that a finger at throw_hard makes throw_max, the fastest throw (only a really hard one comes near the line). With a longer fall than the default a throw is slowed by the square root of how much longer, so a weaker pull sends it further, but not by the square. A thrown marble that reaches the edge at break_out or faster, no lower than out_below under the middle, flies out past it, on any side, and gravity, there towards the circle, brings it back, as strong as it takes to turn back inside the big circle's line, outer_circle.scale; the puck can't zoom out, so there it turns back within out_most_puck radii; every other marble bounces off the edge. Back on a screen, each marble hops up to nudge radii. For glide seconds a thrown marble slides with Inertia's drag where it touches"
 },
 "saver": {
  "kick_gap_ms": 180,
  "back_ms": 450,
  "lift": 2,
  "side": 1.2,
  "pull": 4,
  "hits_every_s": 2.6,
  "pace_start": 0.16,
  "pace": [0.012, 0.4],
  "slow_ms": 600,
  "slow_rate": 5,
  "sink_ramp_ms": 500,
  "note": "The screensaver, on a screen of marbles. After Screensaver after the eyes shut (eyelids.sleep_ms), then the marbles are tossed up one after another, kick_gap_ms apart, fast enough to rise lift radii, up to side radians to a side. They bounce with Elasticity 1, so nothing is lost and they never stop, in a slow world of their own, whatever Fall time says: the pull is pull radii per second squared, and the whole of it runs at a pace (1 is real time) between the two of pace, starting at pace_start and set, as they go, so that a marble meets another once in hits_every_s seconds, on a full screen as on an empty one. A touch only wakes: the marbles lose slow_rate of their speed a second for slow_ms, then gravity comes back over sink_ramp_ms, with your own Elasticity, and they settle at the bottom"
 },
 "back": {
  "r": 36,
  "place": "bottom centre of the circle",
  "gap": 8
 },
 "opening": {
  "ring_px": 70,
  "line_px": 10,
  "ball_px": 26,
  "balls": [17, 12],
  "ways": [[0.8, -0.6], [-0.8, -0.6]],
  "from_y": -220,
  "nudge": 35,
  "ring_ms": 900,
  "drop_ms": 700,
  "grow_ms": 2300,
  "grow": [12, 12.7],
  "gravity": 1100,
  "swell_px": 34,
  "swell_ms": 2400,
  "split_ms": [650, 1250],
  "slide_ms": 550,
  "from": 0.35,
  "speed": 80,
  "home_px": 130,
  "note": "The opening, on the puck and since 1.1.443 in the web app, in the puck's pixels. The ring is ring_px from the middle and line_px thick, the ball ball_px wide, the two colored ones balls in radius; from_y is where the ball waits, nudge its push sideways off the ring. On the web it plays once in a new tab and a tap skips it. The ring draws itself in ring_ms, the ball falls from drop_ms on, under gravity (px a second squared), and comes to a full stop on the ring, where it stays, 1.1 s from landing to leaving, as up to 1.1.417, half a second of it quite still. From grow_ms the ring grows by grow[0] * t + grow[1] * t * t px, t in seconds, until it is the screen's edge, and the ball inside it swells by swell_px and back once in swell_ms. split_ms after grow_ms each coloured ball slides out from behind the ball, for slide_ms, from that part of its size to all of it, and moves on by itself at speed px a second. At the edge the balls become Home's marbles where they are, each in its own colour (the coloured ones Create a seed phrase and I have a seed phrase, the first Settings), growing home_px a second, and the eyes open"
 },
 "hover": { "tries": [[14, 7, 0, -90], [12, 9, 1, -30]], "places": { "right": [118, 0], "middle": [0, 0] }, "places_r": [13, 8], "any": [10, 5], "typing": -134, "off": 5, "air": 9, "rim": 152, "every_ms": 400, "glide_ms": 340, "note": "glide_ms: how long he takes to his new place when the words of a page change, or a page comes with no way there; on the way from page to page he goes as the page does. A page without room for him he leaves over the top edge, and comes back from there. his eyes on a screen that has no face of its own. Three places: the top on the middle line, under the shine of the edge (rim), the right on the middle line (places right), and the very middle. Every page has one of them as its own, the top if it says nothing else; he leaves it only if something that is drawn there is in the way, for the next of the three that is free, with an eye's radius of places_r, from and down to. Then he may stand on a circle; and where all that has no room, the best place anywhere on the page, with a radius of any. He chooses once, when the page is laid out, with the widest words that will stand there. Only a page that is full has none. typing: everything on a typing page is below that. Each try: an eye's radius from, down to; whether they may stand on a circle; how low, on a screen 360 across. off: how far they keep from any word; air: how much more they like" },
 "first": { "at": { "gather": [0, 550], "split": [420, 800], "look": [800, 1050], "circles": 1350 }, "note": "How the first screen comes in after the opening, js/circle-first.js. at: from and to, in ms, one after the other: the opening's balls go to the middle; the light one splits into his eyes; his pupils come; and when the circles begin to fall, as on every other screen (map drop_ms)" },
 "place": { "bar_px": [64, 7], "tap_px": [170, 60], "over_px": 22, "under_px": 36, "edge_px": 14, "foot_px": 18, "quiet": 0.7, "show_s": 4, "fade": 2.5, "move_ms": 320, "fall_s": 0.5, "spring": 34, "back": 0.42, "flat": 0.05, "round": 13, "ask_s": 0.3, "carry_s": 5, "nudge": { "wait_s": 0.5, "s": 1.8, "times": 2, "bar_px": 12, "circle_px": 5 }, "note": "Web only: the bar under the round screen that moves it lower or higher in the window. nudge: once the circle has landed the bar moves down and up by bar_px, times over, less each time, for s seconds, and the circle with it by circle_px. The circle goes with the finger and stays where it is let go; a tap takes it all the way down, and the next one back to the middle. bar_px: the bar; tap_px: where a finger takes it, which begins over_px above the bar, so that a finger that comes down a little over it has it too; under_px: from the circle to the bar, which never touch; foot_px: from the bar's top to the foot of the window when the circle is as low as it goes: the bar itself nearly at the foot, and still whole; fall_s: how long the circle takes to drop in from above the window; spring: for a page that carries the frame; back: the part of its speed that a bounce gives back; flat: how flat it gets where it lands from all the way up, round: how fast it is round again; edge_px: the least room to the window's edges; quiet: how much of the bar shows while nobody holds it; show_s: for how long after it was last used, or after a touch in the room under the circle, and then it fades away, fade: how fast. ask_s: in a frame, how long the page around it has to say that it brings the circle in; carry_s: and at most how long it takes for that (js/circle-framed.js). Where it is: shared/settings.js view_down" },
 "room": { "top": 0.14, "clear": 0.8, "floor": [[-0.75, 0.02], [-0.1, 0.1], [0.12, 0.13], [0.7, 0.03]], "lamp": [0.1, 2.1, 2.4, 0.5], "pool": [0.34, 1.7, 0.3, 0.3],
  "shadow": { "low": 0.045, "lifts": 2.6, "spreads": 0.9, "is": [[1.2, 0.17, 0.5], [0.74, 0.085, 0.5], [0.36, 0.04, 0.45]] },
  "note": "Web only: the room that the round screen stands in (js/circle-room.js), in the page's own two colors, in radii of the circle with its case. One shade from top to bottom, with no line in it: top, how much darker than the page's color it is up there; clear, down to where it is that color again, in parts of the way to the circle; floor: from the circle's foot, how far down and how dark there. lamp: the light on the wall, how far down its middle is, how wide and high it is to each side, and how bright; pool: the same on the floor, from the circle's foot. shadow: the circle's own, on the floor, low: its middle under the circle's foot, is: soft rounds on one another, half their width and height and how dark; lifts: how fast it gets lighter as the circle is higher up, spreads: how much wider" },
 "sizer": { "knob_px": 52, "length_px": 340, "edge_px": 22, "catch": 0.018, "note": "the web app's slider for Size on screen: catch: how near the usual size, in parts of the slider, it holds on to it" },
 "texts": { "title_px": [26, 21.67, 19.5], "say_px": 19.5, "note_px": [17.33, 15.17], "name_px": [21.67, 19.5, 17.33, 15.17, 13], "name_from": [0.389, 0.278], "foot_px": [19.5], "foot_w": [1.389, 1.167, 0.944], "row": 1.167, "note": "The web app's writing, in the same parts of the circle as on Jonemo itself, whose letters are 24, 20, 18, 16, 14 and 12 of its glass's 360 px: title_px: the name of a page; name_from: a circle that is at least so big, in radii of the glass, starts with the first of name_px, the next with the second, any other with the third; foot_w: how wide the lines under a name may be; say_px under a title or at a page's foot, note_px on a circle under its name, by how big the name is; name_px: a circle's name, the biggest that has room; foot_px: say_px on a page of circles, smaller where they leave no room; row: from one row to the next, in letters" },
 "rows": { "edge": 0.84, "even": 0.22, "more": 2, "name_four": 25, "title_px": [26, 21.67, 19.5], "sub_px": [19.5, 17.33], "sub_rows": [3, 9], "head_y": 0.33, "note": "name_four: a name in a circle of so many letters or more may also stand in four lines, when that makes its circle smaller (js/circle-map.js breaks, main/ui.c words_breaks); a shorter one has three at most, as ever. head_y: how far under the edge a page's title stands since 1.1.450, in radii, so that his eyes have their place under the shine of the edge. Every text of more than one row, on the puck and in the web app (js/circle-rows.js, main/rows.c). edge: no letter further out than this, in radii: the rounded edge, 7.5% of the width, begins at 0.85. even: rows are alike when the shortest is at most so much shorter than the longest; more: up to so many rows more than the fewest, if that makes them clearly more alike. title_px, sub_px: a title or the text under it that has no room gets smaller by one of these, then stands lower; sub_rows: more rows than this, for each of those sizes, and the text gets smaller. Not for the words of a phrase, which stand in columns, nor for addresses, which have their own rows" },
 "turn": { "ms": 400, "note": "how long the two colors of every circle take to change places when Invert colors is tapped" },
 "case": {
  "width": 0.02, "color": "base_dark",
  "note": "The web app's rim round the round screen, as the puck has a real one. It lies just outside the screen, over everything, and never moves. Its color is Home's own, so out of dark mode it changes with it, and it is always the opposite of what is round it. width: part of the circle's own width; it fits in the border that settings.js view_size leaves"
 },
 "outer_circle": {
  "scale": 10,
  "line_px": 3,
  "edge": "base_dark",
  "colour": "base_light"
 },
 "home_circle": {
  "colour": "base_dark"
 },
 "version_label": {
  "place": "bottom right of the screen, inside the safe area",
  "inset": 10,
  "font_px": 12,
  "weight": 600,
  "colour": "base_dark",
  "background": "base_light",
  "radius": 9,
  "pad": [
   4,
   7
  ],
  "text": "number only, no v"
 },
 "choice": {
  "quiet_ink": 0.62,
  "note": "Marbles of which one is on, as the ready palettes: the one on has its writing in full, the others have theirs grayed, quiet_ink of the way from the marble's own colour to its writing colour. No ring, no line round any"
 },
 "coins": {
  "base": 0.21, "share": 0.24, "biggest": 1.5, "logo_y": -0.26, "name_y": 0.36,
  "line_y": -0.7, "line_px": 0.085, "words_px": 0.1, "read_ms": 1400, "turn_ms": 220, "drawer": 72, "drawer_wait_ms": 700,
  "note": "Other coins, the drawer over My coins: the sheet that Settings comes on everywhere else (home_top, sheet). Every coin starts under My coins. When that page opens, the sheet's edge comes down by itself drawer px of the 360 glass, drawer_wait_ms after the page, says Drag here to remove, and goes up again as on the first screen. A coin that is held brings it down as far, and it says Drop to remove; let go over it, the coin goes up and out. A pull from the top brings all of it, with the other coins on it, and a swipe up puts it away. In Other coins only one line, at line_y, says 'Tap a coin to add it': a tap turns the coin's colours round and after turn_ms it falls through the arc, back to the others. With none left, 'You've added / all the coins', and read_ms later it goes back by itself. base: the radius of the smallest coin when there are few, share: with more of them, their squares together; biggest: the first one against the last; logo_y, name_y: where a coin's logo and its name stand, in the coin's own radii, the name clear of its shaded edge. Lengths are parts of the circle's radius"
 },
 "meter": {
  "w": 150, "h": 8, "track": 0.18, "gap": 5, "word_px": 13, "ms": 200, "y": -130, "eyes_y": -153, "eyes_px": 11, "eyes_room": 22,
  "note": "The one progress bar, on every screen that shows how far something is: the app's own, from the step where a story's strength is worked out. Round ends, the empty part track of the ink, the words word_px high gap under it. Lengths are parts of a circle 360 across. Over a code that fills the glass his eyes, the bar and its words take the place of the line there: eyes_y, y, from the middle; he is eyes_px a radius, or smaller, with a face on, so that all of him is eyes_room high. No ring anywhere"
 },
 "film": { "fps": 30, "bitrate": 1200000, "sizes": [1080, 720], "live_s": 180, "most_px": 620, "frame_px": 540, "wait_s": 30, "finger": { "r": 20, "press": 4, "line": 1.7, "fill": "#C8D3EA66", "color": "#C8D3EA" }, "stages": [0, 20, 39, 60, 75, 94, 111, 138, 161, 176, 195, 245], "note": "Make a video, on the web only (js/circle-film.js, js/film-studio.js). sizes: how many pixels the square video has, the second where a phone can't do the first; live_s: the longest that What I do films; most_px: the round screen while a video is made; frame_px: the size the show is drawn for; finger: where a touch is, on a screen 360 across; stages: when each part of his show starts, in seconds, only for how far the bar is" },
 "wave": {
  "points": 32, "line": 0.016, "gate": 2.2, "least": 40, "most": 900, "loud": 8000, "curve": 0.8, "rise_ms": 11000, "drop_ms": 90, "fall_ms": 130, "glass": 0.955,
  "listen": { "w": 0.9, "y": -0.755, "h": 0.15 }, "mic": { "w": 1.3, "y": -0.22, "h": 0.13 }, "go": { "w": 1.3, "y": 0.32, "h": 0.13 },
  "note": "Every wave there is, one drawing: a string from side to side, held at both its ends. In a quiet room it lies still and straight; a sound makes it swing in the shape of that very sound, and it comes to rest again (fall_ms). What the room and the microphone hum by themselves is measured all the time: it follows what gets quieter at once (drop_ms) and what gets louder slowly (rise_ms), never above most. A sound has to be gate times as loud as that to move the string; from there it swings further the louder it is, by the ear, up to loud, of 32767. points: how many of them the string is drawn through; line: how thick; w: how long; h: how far it goes to either side, but never past the glass's own edge (glass). listen: at the top of a page that listens, over its code; mic: picking the microphone; go: waiting for the go signal of a payment, under its words. Lengths are parts of the glass's radius from its middle, down being more. What Jonemo hears a message with has nothing to do with it"
 },
 "recorder": {
  "live": { "w": 1.5, "y": -0.05, "h": 0.15, "ask_y": -0.108, "ask_h": 0.085 }, "whole": { "step": 0.0359, "y": -0.2, "h": 0.19, "rest": 0.38, "reach": 0.25 },
  "word_y": -0.545, "time_y": -0.325, "ask_text_y": 0.045, "stop_r": 0.265, "delete_r": 0.19, "name_y": -0.6, "line_y": -0.475, "times_y": 0.085, "play_sign": 0.21, "sure_r": 0.37, "beat_s": 1, "said_ms": 2400, "tell_s": 3600,
  "least": 0.18, "more": 0.08, "from_s": 5, "times": 20, "a_page": 8,
  "note": "The voice recorder. Lengths are parts of the glass's radius from its middle, down being more. live: the string while it records, lower while it asks for the time. whole: a whole recording as such a string, 40 swings as far as it was loud there, what is still to be played as faint as rest; a finger as near as reach goes to that place. least, more, from_s, times: a recording's circle grows with the logarithm of its length, from 5 seconds to 100. tell_s: with less room than that left, it says how much"
 },
 "side": {
  "r": 0.42, "peek": 0.3, "small": 0.24, "y": -0.02, "low": 0.46,
  "note": "A circle that peeks in at the left or right edge beside a page's own things: Next, Use or Add on the right; on the left the way out, only where the bottom arc is something else (Don't sign). r its radius, peek how far in it shows, small beside a code that fills the glass, y its middle, or low beside a column of words, as parts of the circle's radius. The bottom arc is never split in two"
 },
 "leaf": {
  "start": 4, "flick": 1, "turn_at": 0.33, "spring": 12, "give": 0.25,
  "note": "Whole pages turned one at a time by a finger anywhere on them: an open address, the pages to read. The page is under the finger from the first touch on (start: pixels, of a circle 390 wide, until it is told which way), and when it lets go the page goes on from where it is, at the finger's own speed, and comes to rest: spring, a second's part. It goes on to the next after turn_at of the way, or with a finger faster than flick, in pages a second; else back. Past the last one it gives, give of a page at most. A finger that comes while it still moves takes it where it is, and each quick swipe counts."
 },
 "address": {
  "rows": 3, "rows_code": 2, "room": 1.3333, "px": 0.1333, "line": 0.93, "code_y": 0.4, "code_gap": 0.11, "code_px": 0.106, "code_room": { "web": 1.32, "puck": 1.32 }, "long": { "from": 48, "rows": 3, "y": 0.374, "gap": 0.1, "px": 0.1 },
  "note": "An address, wherever one stands: every letter, in the letters that are right for its coin, cut into rows that come out most alike and then evened out to the same length, with no gaps in it. rows on a page of its own things, rows_code under its code. room: the longest a row may be; px: the largest letters, code_px under a code; all parts of the circle's radius. line: from row to row, of the font's own line height. code_y, code_gap: the first row under a code and from one to the next; code_room: how wide a row may be there, narrower on the web, where Copy and Share stand beside it; long: the same for one of so many letters or more, which takes a row more"
 },
 "addresses": {
  "name": { "y": 0.595, "px": 0.122, "wide": 1.3, "least": 0.86, "line_y": 0.728, "line_px": 0.102, "gap": 0.133, "three": [0.1, 0.1], "said": 1.25, "old": 0.55 },
  "row": { "y": -0.782, "logo": 0.27, "side": 0.12, "apart": 0.1, "faint": 0.42, "rim": 0.02, "leave": 0.07 },
  "code_top": -0.47,
  "code_bottom": 0.34,
  "short": { "y": 0.42, "px": 0.09, "least": 5 },
  "head_y": -0.52, "head_px": 0.1, "logo": 0.13,
  "page": 1.42, "page_down": 1.3,
  "marbles": { "r": 0.105, "big": 0.172, "send": [-0.72, 0.32], "copy": [-0.42, 0.728], "share": [0.42, 0.728], "key": [0.72, 0.32], "off": 0.42 },
  "back": { "name_y": -0.811, "name_px": 0.111, "path_y": -0.672, "path_px": 0.1, "per": 4, "row": 4, "px": 0.139, "y": -0.467, "line": 0.178, "gap": 0.05, "free": 0.05, "long": { "from": 48, "px": 0.122, "y": -0.506, "line": 0.139, "gap": 0.061 }, "cell": 2.5,
    "veil": { "after": [0.15, 0.111], "low": 0.475, "w": 1.311, "rows": [0.23, 0.27], "sides": 0.42, "foot": 0.87, "ink": 0.95, "blur": [0.025, 0.068] }, "eye": [0, 0.728], "eye_r": 0.139, "both": { "show": [-0.16, 0.69], "show_r": 0.18, "eye": [0.195, 0.705] } },
  "key": { "name_y": -0.742, "path_y": -0.625, "px": 0.1, "code_y": -0.125, "code": 0.811, "text_y": 0.36, "per": 18, "text_px": 0.1, "line": 0.115, "long": { "from": 55, "per": 22, "text_px": 0.089, "line": 0.111 }, "longest": { "from": 67, "code_y": -0.22, "code": 0.622, "text_y": 0.235 }, "signs": [0.189, 0.783], "near": 0.24, "give_r": 0.122, "why_y": 0.16, "show_s": 10, "ring": { "r": 0.961, "w": 0.028, "track": 0.2 }, "warn_s": 10, "said_s": 2, "wipe_s": [60, 600] },
  "note": "An open coin, a page with two sides. The front: its code in the middle, straight on the coin's own colour, with nothing round it; under it the address on one row exactly as wide as the code, as many letters at both ends as fit and dots between them (short: y, px, least: so many at each end at least), and everywhere else the whole address: in the code, copied, shared, and on the back. Over them the area at the top (top_area) in the page's two colors the other way round, with the coins alone: logo the one in front, side the ones beside it, apart from it by that much, faint; one that comes nearer than rim to the glass's edge goes, over the last leave of its way. name: what is on the address and the coin's name, y the middle of their row, up to wide; wider than that a dollar coin's letters get smaller, to least of their size, and after that the amount has a row of its own, and one still too wide has fewer digits after the point, never rounded up; not known, the name stands alone; old: how much ink an amount has that was seen a while ago and couldn't be asked again since. Under it the address's number, line_y, line_px; gap: from one row to the next; three: letters and gap where the amount has a row of its own. said: how wide what it says for a moment in the number's place may be; wider than the room between the two signs, they go for that time. The code fills code_top to code_bottom, in squares of whole pixels. A finger on the page moves it: up and down to another address, page_down apart, under the area, and sideways to another coin, page apart. On the area, sideways turns the coins. Between two coins the colours mix by how far it has turned. Each coin keeps the address it was left on. marbles: Send and the eye, circles of radius big that stand still, and the web app's bare signs Copy and Share beside the number, r where a finger counts; off: how much of Send shows where only receiving is built. back: the eye turns the page over (turn), in the coin's two colors as its circle has them after a tap: name and number, the path, the whole address in groups of per letters, per groups a row, cell letters' heights wide and gap apart, all letters smaller where a wide group would come nearer than free to the next, long: the same for one of so many letters or more; under it, after so much, down to low, veil: three straight rows of made-up marks, blurred, never the key: rows: the first one and from one to the next, in parts of its height; every row is blurred by the first of blur and from sides on, in parts of half its width, more and more by the second, while it fades to nothing; over the first and under the last it fades from foot on, in parts of half its height, under it at the bottom the same eye, eye, and where there is a key to show, the circle that shows it beside it, both. key: the key alone, for show_s, with a ring round the glass that runs out: name, path and kind, its code, its letters per a row, smaller from long on, and from longest on with a smaller code; signs: Copy and Share, web app only. A tap on one opens a warning that goes by itself after warn_s unless its circle is held (erase.hold_s); said_s: how long the back says that it is done; wipe_s: the clipboard is emptied after the first, where the browser lets a page do that, and not after the second. head_y, head_px, logo: the coin and the number over the code in a picture to share. Lengths are parts of the circle's radius, from its middle"
 },
 "coin_colours": {
  "btc": { "fill": "#F7931A", "ink": "#FFFFFF", "inverse": ["#FDE8DA", "#C17314"], "address": ["#D9730A", "#FFFFFF"],
   "source": "bitcoin.org, as recorded in simple-icons; the Bitcoin logo file in trustwallet/assets has the same orange family. Tapped: the mark is 22% darker than the brand color, just enough to read 3 to 1 on its white" },
  "eth": { "fill": "#627EEA", "ink": "#FFFFFF", "inverse": ["#E7E8FE", "#627EEA"], "address": ["#627EEA", "#FFFFFF"],
   "source": "the blue of the usual Ethereum coin icon, spothq/cryptocurrency-icons. The best known Ethereum icon, white on this blue. ethereum.org names no single color: its own purple diamond file is grayer, and it also gives a gray and a white one" },
  "xrp": { "fill": "#23292F", "ink": "#FFFFFF", "inverse": ["#F6F9FC", "#23292F"], "address": ["#23292F", "#FFFFFF"],
   "source": "XRP logo in trustwallet/assets; the same color is in XRPLF/xrpl-dev-portal. The official mark is black and white; this near-black with white is its own coin icon" },
  "sol": { "fill": "#9945FF", "ink": "#FFFFFF", "inverse": ["#F5EAFD", "#9945FF"], "address": ["#9945FF", "#FFFFFF"],
   "source": "solana.com/branding. The mark is a gradient from this purple to green #14F195, often on black; the brand's purple with the white mark is taken, as one flat color can't carry the gradient and three coins are near-black already" },
  "trx": { "fill": "#DC062B", "ink": "#FFFFFF", "inverse": ["#FCECEC", "#DC062B"], "address": ["#DC062B", "#FFFFFF"],
   "source": "tron.network brand guidelines PDF. White on red is one of the versions its guidelines allow" },
  "doge": { "fill": "#C2A633", "ink": "#FFFFFF", "inverse": ["#F7F6E0", "#A38B2B"], "address": ["#A48C2B", "#FFFFFF"],
   "source": "simple-icons and spothq/cryptocurrency-icons. The best known coin icon, white on gold; no official brand page found. Tapped: the mark is 16% darker than the brand color, just enough to read 3 to 1 on its white" },
  "xlm": { "fill": "#FDDA24", "ink": "#000000", "inverse": ["#000000", "#FDDA24"], "address": ["#FDDA24", "#0F0F0F"],
   "source": "stellar/stellar-design-system on GitHub. The mark is officially black, also shown on white; the brand's own yellow is taken as the circle" },
  "zec": { "fill": "#F4B728", "ink": "#231F20", "inverse": ["#231F20", "#F4B728"], "address": ["#F4B728", "#231F20"],
   "source": "zcash-icon-fullcolor.svg in zcash/logos on GitHub. Zcash's own icon file: a dark Z on yellow. Many sites show an unofficial white Z" },
  "ltc": { "fill": "#345D9D", "ink": "#FFFFFF", "inverse": ["#E4EAF2", "#345D9D"], "address": ["#345D9D", "#FFFFFF"],
   "source": "litecoin-foundation wallet apps on GitHub" },
  "near": { "fill": "#00EC97", "ink": "#000000", "inverse": ["#000000", "#00EC97"], "address": ["#00EC97", "#000000"],
   "source": "near/near-wallet and near/near-discovery-components on GitHub. The mark is black; the brand's green is taken as the circle" },
  "atom": { "fill": "#2E3148", "ink": "#FFFFFF", "inverse": ["#F3F2F7", "#2E3148"], "address": ["#2E3148", "#FFFFFF"],
   "source": "ATOM logo file, cosmos/chain-registry on GitHub. The logo file has gray-white rings on this near-black; the best known icon has them white" },
  "algo": { "fill": "#2D2DF1", "ink": "#FFFFFF", "inverse": ["#EAEFFE", "#2D2DF1"], "address": ["#2D2DF1", "#FFFFFF"],
   "source": "algo-blue in algorandfoundation/reti on GitHub; algorand.co/brand-hub offers the logo in blue. The current brand blue with the white mark; older files are black and white" },
  "kas": { "fill": "#70C7BA", "ink": "#FFFFFF", "inverse": ["#E8F9F3", "#55978D"], "address": ["#56998F", "#FFFFFF"],
   "source": "kaspanet/rusty-kaspa on GitHub; the logo file in aspectron/kaspa-ng is white and #6FC7BA. Tapped: the mark is 24% darker than the brand color, just enough to read 3 to 1 on its white" },
  "vet": { "fill": "#15BDFF", "ink": "#FFFFFF", "inverse": ["#E1F5FE", "#1093C7"], "address": ["#1198CD", "#FFFFFF"],
   "source": "VET logo in trustwallet/assets and spothq/cryptocurrency-icons. The best known coin icon, white on light blue. vechain.org now also has a purple #7266FF, close to Ethereum's and Solana's. Tapped: the mark is 24% darker than the brand color, just enough to read 3 to 1 on its white" },
  "dash": { "fill": "#008DE4", "ink": "#FFFFFF", "inverse": ["#D9EEFF", "#008ADF"], "address": ["#008DE4", "#FFFFFF"],
   "source": "dash.org/brand-guidelines. Tapped: the mark is 2% darker than the brand color, just enough to read 3 to 1 on its white" },
  "rune": { "fill": "#1C2731", "ink": "#33FF99", "inverse": ["#33FF99", "#1C2731"], "address": ["#1C2731", "#33FF99"],
   "source": "RUNE icon file, thorchain/Resources on GitHub. The bolt is a gradient from this green to #00CCFF on near-black; the green end is taken" },
  "base": { "fill": "#0000FF", "ink": "#FFFFFF", "inverse": ["#E6E6FF", "#0000FF"], "address": ["#0000FF", "#FFFFFF"],
   "source": "base.org/brand and the logo files in trustwallet/assets: the square and this blue, which are white on blue or blue on white" },
  "arb": { "fill": "#213147", "ink": "#12AAFF", "inverse": ["#12AAFF", "#213147"], "address": ["#213147", "#12AAFF"],
   "source": "the Arbitrum logo in trustwallet/assets and 0xa3k5/web3icons: a dark blue ground with a lighter blue and white in it. The lighter blue is taken for the mark, as rune has its green" },
  "op": { "fill": "#FF0420", "ink": "#FFFFFF", "inverse": ["#FFE5E8", "#FF0420"], "address": ["#FF0420", "#FFFFFF"],
   "source": "ethereum-optimism/brand-kit on GitHub, as recorded in simple-icons. White on red" },
  "pol": { "fill": "#7B3FE4", "ink": "#FFFFFF", "inverse": ["#F0E9FD", "#7B3FE4"], "address": ["#7B3FE4", "#FFFFFF"],
   "source": "polygon.technology, as recorded in simple-icons. The mark is white or this purple" },
  "bnb": { "fill": "#0B0E11", "ink": "#F0B90B", "inverse": ["#F0B90B", "#0B0E11"], "address": ["#0B0E11", "#F0B90B"],
   "source": "the BNB Chain logo in trustwallet/assets, the yellow as recorded in simple-icons from bnbchain.org. Yellow on near-black, as on its own icon; the other way round it would be Zcash's pair" },
  "avax": { "fill": "#E84142", "ink": "#FFFFFF", "inverse": ["#FDEBEB", "#E84142"], "address": ["#E84142", "#FFFFFF"],
   "source": "the Avalanche logo in trustwallet/assets. White on red" },
  "linea": { "fill": "#61DFFF", "ink": "#121212", "inverse": ["#121212", "#61DFFF"], "address": ["#121212", "#61DFFF"],
   "source": "the Linea logo in trustwallet/assets, in its two brand colors: near-black on cyan, since BNB Chain is near-black already" },
  "zksync": { "fill": "#4E529A", "ink": "#FFFFFF", "inverse": ["#ECECF8", "#4E529A"], "address": ["#4E529A", "#FFFFFF"],
   "source": "the darker of the two arrows in the ZKsync logo in trustwallet/assets; the lighter one, #8C8DFC, is close to Ethereum's and too light under white" },
  "usdc": { "fill": "#2775CA", "ink": "#FFFFFF", "inverse": ["#E5EFF9", "#2775CA"], "address": ["#2775CA", "#FFFFFF"],
   "source": "the USDC logo in trustwallet/assets, Circle's blue for it. White on blue; the ring and the dollar sign of the mark, without the disc they stand on" },
  "usdt": { "fill": "#26A17B", "ink": "#FFFFFF", "inverse": ["#E3F5EF", "#26A17B"], "address": ["#26A17B", "#FFFFFF"],
   "source": "the Tether logo in trustwallet/assets, Tether's green. The mark is the newer one of 0xa3k5/web3icons, which has no circle" },
  "note": "Each coin in its own logo's colours, in the order of the coin list. fill and ink are the marble and its logo and letters: the official pair. inverse is the marble as a tap turns it. White is right here, on the coins only, but not one white for all: 12 of the 16 have a white logo, so tapped they would all be the same. Each of those has its own white, a breath of its coin's color, told apart side by side. address is the coin's open screen, the page and everything on it, the code too: the marble's own two colors, the page deepened just until they stand 3.3 to 1 or better, as in his pick for Bitcoin. A light code on a color is read by the phones' cameras and by the app's own scanner. source says where the colours are from; more in the puck's docs/coin-colors.json"
 },
 "typed_signs": {
  "x": [-0.68, 0.56], "y": 0.36, "pass_y": 0.18, "high": 0.13, "px": 15, "line": 1.3, "switch": 0.95, "field": 0.43,
  "note": "The web app only, js/typed-signs.js: the row under a text that is opened, when it holds curly quotes that a phone may have put in. x: where its words start and where its switch stands, y: its middle, pass_y: the same under a passphrase, high: how far over and under it a tap counts, in parts of the circle's radius from its middle; px: its letters, line: from one of its lines to the next; switch: how big that is; field: how high the field of a long text is over it, which is 0.78 without it"
 },
 "text_input": {
  "frame": "none",
  "tint": "none",
  "px": 19,
  "weight": 600,
  "hint_ink": 0.55,
  "note": "A text input field that is a rectangle 'doesn't fit well with the rest of the interface'. Text you type stands straight on the circle, in its writing colour, centred, with a cursor and nothing round it or behind it"
 },
 "add_steps": { "text_px": 16, "line": 1.25, "sign_px": 34, "beside_px": 14, "gap_px": 20, "width": 1.42, "middle": 0.06, "note": "The steps of Add to Home Screen (js/circle-add.js): each with its sign beside it, on px of a 390 wide phone; middle in parts of the circle's radius, down being more" },
 "reading": {
  "top": -0.72,
  "bottom": 0.62,
  "bottom_marbles": 0.24,
  "width": 1.36,
  "head_px": 20,
  "text_px": 18,
  "line": 1.42,
  "gap": 12,
  "mono_px": 12,
  "smallest": 0.66,
  "dots_y": 74,
  "dot_px": 3,
  "dot_gap": 13,
  "turn": 1.2222,
  "settle_ms": 220,
  "step_deg": 90,
  "note": "Nothing opens the old square pages. Longer reading, like Why it is safe, is pages on the carousel: a swipe sideways turns to the next, on a drum of radius turn, with a dot for each. top, bottom (bottom_marbles where a page has a marble) and width are parts of the circle's radius; the writing shrinks to smallest of its size at most when a page is long. Jonemo has the same pages since 1.1.473, with the next smaller letters when a page is long"
 },
 "carousel": {
  "radius": 0.2823,
  "step_deg": 48.92,
  "seen_deg": 80,
  "end_size": 0.3,
  "size_curve": 3,
  "shade": 1.8, "shade_pic": 1.3, "deep": 0.55,
  "nudge": { "by": 0.32, "wait_s": 0.9, "s": 0.9 },
  "px": 30, "word": 0.64, "room": 48, "gap": 5, "even": [36, 22], "mag": 1.3,
  "pic": 0.18,
  "finger": 50,
  "tap": 8, "tap_on": 16,
  "five": { "radius": 0.3889, "step_deg": 27.5, "finger": 32, "like": 0.72, "shade": 5.764, "deep": 0.5 },
  "tall": { "radius": 0.6, "step_deg": 22.5, "finger": 46, "like": 0.87, "shade": 5.764, "deep": 0.5 },
  "runs": { "drag": 2.2, "snap_speed": 2.5, "settle": 7, "fastest": 45 },
  "end_pull": 0.45,
  "language": { "y": -0.04, "wide": 0.874 },
  "network": { "y": 0.07, "high": 0.84, "step_deg": 18, "px": 24, "name": [-0.28, 0.83], "sum": [0.5, 0.52], "tap": 0.1 },
  "unit_ink": 0.8,
  "words_right": 0.3278,
  "rows": { "wheel_x": 0.09, "words_x": -0.2, "first_y": -0.5556, "step_y": 0.3222, "five_y": -0.444, "five_step": 0.2389, "big": { "title_y": -0.578, "y": -0.317, "step": 0.328, "px": 38, "word_px": 20, "lead": -6, "wheel_x": 0.072, "words_x": -0.261, "unit_x": 0.261 } },
  "end_note": "word: a word among numbers, as Never beside 120, is so much smaller, so that it weighs no more than they do. A wheel stops at its first and its last, and nothing stands beyond; only numbers that roll over go round: the hours, minutes, days and months, an angle. end_pull: how much of a finger's way counts past an end, before it springs back; a flick stops there",
  "note": "The one carousel, the one of Settings > Display > Brightness. js/carousel.js draws and turns it on the web and puck-firmware/main/carousel.c on the puck; nothing else draws one. Its items are numbers, words or pictures, side by side or, for words, one above another (up). How it looks: a drum of radius, as part of the radius of the circle that fits the screen, that is not drawn itself: only what is written on it is. Items are step_deg apart, seen seen_deg to each side. Every column of a number (row of a word) lies on the drum at its own angle t, n being t over seen_deg: it is 1 - (1 - end_size) * n to the size_curve as big, and has the cosine of t, to the power of shade, of the writing's color: all of it right in the middle, less and less from there on, as on a drum that is lit from the front, so that the ones beside the one in front are there but not to be read. deep: over so much of the half width, from the side in, all of that goes on down to nothing: m being how far into it, 0 to 1, times 1 - m to the power of 1 + 4 deep squared + shade / 6. shade_pic: the same for pictures. px: the writing in front, on a circle of 390 (28 on the puck's 360); pic: a picture's height in front, a part of the circle's radius. mag: on every wheel the one in front is so many times as big as the drum alone would show it against the others: it keeps its size, and they get smaller on their way from it. One longer than room, px of 390, is a little smaller. even: the writing beside the one in front that is narrower than two digits, even[0] px, or lower, even[1] px one above another, stands that much nearer, so that its near edge is always at the same place: a lone 1 beside Off would else be all in the dark. gap: two beside each other that would come nearer than so many px stand further apart. like: how big and how dark an item of five or tall is, is that of one of the three turned so many times as far, so that the last word that is shown looks like the one beside of three. How it turns: it follows the finger, finger px (of 390; 50 on the puck too) from one item to the next, and lets go onto the nearest; a tap (moved less than tap px) on one at the side brings it in front. A long list of words runs on after a flick: runs, slowing by drag until under snap_speed items a second, then easing onto one. high, where a page says so, as Parts and Connect to Wi-Fi: a drum of that height, with step_deg from one to the next. five: for a long list of words to look through, as the puck's when typing your words: five in view on a wider drum, half as far apart, and everything else the same. rows: of a page of rows, as Interaction's: the middle of the carousels wheel_x right of the circle's, the words ending at words_x, on the puck the first row first_y from the middle and the rest step_y apart. big: the few of Backlight, under its name (title_y), with bigger numbers, px, and a word or two each, word_px, lead between two rows of them (all on the puck's 360), and unit_x from the numbers to 'seconds'. words_right, unit_ink: 'seconds' beside it. tall: for changing one word on a screen of its own, five words and the edges of two more, over twice as high. word: changing a word of the story: use_r, own_r, its two circles; y, its place from the middle; wide, the room for a word; the line it stands in above it at line_y"
 },
 "words": {
  "cols": 3, "px": [26, 23.83, 21.67, 19.5, 17.33, 15.17], "room": [-0.5, 0.289, 0.2], "edge": 0.86, "num_ink": 0.59, "num_px": 15.17, "head": { "title_y": -0.567, "title_px": 18 },
  "secret": { "x": 70, "w": 116, "most": 18, "low": 0.506 }, "set_ms": 2600,
  "note": "secret: on Jonemo, the line that says to keep them secret beside the sign for others: how far right of the middle its own middle is and how wide; without that sign it stands under them, up to most words, since more of them need its room. set_ms: how long All set shows at the end of the setup before Home comes. The words of a phrase, wherever they are listed, tabbed as in the old cards. They go across, in cols columns: in each, all words start at the same left edge, and their numbers end at one right edge in a narrow column before them. The columns together stand in the middle of the circle. px: the sizes of their letters, the first with which all of them fit between the two rows of room, in radii from the middle (the third: where more stands under them), and no further out than edge; num_px: a number's letters; num_ink: a number is that share of the way from the page's color to its ink, so that the words read alone. low: where the line between the two signs ends in the web app"
 },
 "hold": { "ms": 400, "px": 10, "note": "A finger held still: for so many ms, having moved no more than px pixels of a circle 360 across, it leaves Game, Sing and iPod, which have no bottom arc" },
 "popup": { "y": -70, "px": 20, "pad": [20, 13], "r": 24, "shows_ms": 2500, "fade_ms": 500, "note": "The line that says how to leave those three (shared/menu.js bottom_arc.game_popup), in the page's two colors turned round: its middle y from the circle's middle, its letters px high, the room round them, its corners r; there for shows_ms, gone in fade_ms. Pixels of a circle 360 across, as game, sing and click_wheel" },
 "game": {
  "most": 40, "start": 12, "sizes": [18, 24, 30, 22, 34, 16], "finger": 20, "push": 1.7, "look_ms": 250, "still_px": 2,
  "note": "Developer > Game: at most most balls, the oldest goes first; it opens with start of them, of the radii sizes in turn. rim: how far they stay from the edge. finger: how thick a finger is, push: how hard it hits. Where none has moved still_px in look_ms the pile lies still until a touch. They fall and bounce as the Simulator says. Colors: the palette's looks in turn, each and then its inverse, but none like the page's own"
 },
 "sing": {
  "x": 112, "r": 15, "edge": 44, "gates": 3, "gap": 116, "gap_y": [120, 240], "wide": 26, "apart": 180, "pace": 72, "sink": 260, "middle_hz": 200, "hz": [80, 1000],
  "dust": 6, "dust_r": 7, "dust_ink": 0.7, "points_y": 35, "words_y": 250, "words_ms": [3200, 600],
  "ear": { "rate": 24000, "quiet": 0.0018, "full": 0.0916 },
  "note": "Developer > Sing. The ball stands at x and is r big, never nearer than edge to the top or the foot. gates of them, wide, apart from one to the next, come in at pace pixels a second, each with a gap round gap_y; with no sound the ball sinks. middle_hz: the note in the middle to start with; hz: the notes it hears. dust: the little balls the voice blows about. Each gate is in the palette's next look, in that of its two colors that stands clear of the page. words_ms: how long the lines that say how to play are there, and how long they take to go. ear: samples a second it looks at; quieter than quiet there is no note, full is as loud as it gets, both the sound's root mean square, 1 being the most a microphone gives"
 },
 "line": {
  "ground": 92, "half": 188, "wide": 5.4, "hz": 120, "hz_small": 60, "fps": 30, "fps_small": 20,
  "words_y": 118, "words_row": 19, "words_most": 3, "words_edge": 6, "words_px": [16, 14], "pause_ms": 1800, "alone": 3,
  "note": "Developer > Line stories (task 18; js/line.js, main/line.c): the fellow who is one line and acts a poem out, in the page's two colors. Pixels of a circle 360 across, from its middle, down being more. ground: where the line lies; half: how far it goes to each side; wide: how thick it is. hz: how many times a second his movement is worked out, fps: how many pictures a second Jonemo draws of it, both also for the small puck, whose chip is slower. The line of the poem that he acts stands under the ground, in the writing of a page's text: its first row's middle at words_y, each next one words_row lower, at most words_most of them, words_edge from the edge of the circle, words_px high, the second size where a line is too long for the first. pause_ms: from the end of one story to the next. alone: after so many stories with no finger on the glass the screen may dim and sleep as elsewhere"
 },
 "click_wheel": {
  "ring": 0.6, "step_deg": 15, "fast": [500, 900], "tap_deg": 6, "screen": 216, "rows": 5, "row": 26, "row_w": 172, "row_y": 50, "title_y": 30, "line_y": 45, "how_y": 192, "menu_y": 26, "sign_x": 32, "play_y": 328,
  "note": "Developer > iPod: the ring begins at ring of the radius; every step_deg is one row of the list, two rows where the finger turns faster than fast[0] degrees a second and three past fast[1]; turned less than tap_deg it was a tap. screen: how wide the little screen in the middle is, in the page's two colors turned round; rows: how many rows it shows, each row high and row_w wide, the chosen one in the page's color. The other numbers are places, from the top of that screen, and for menu_y, sign_x and play_y from the edge of the circle"
 },
 "click": {
  "ms": 12, "noise": [0.7, 0.6], "tones": [[3200, 0.55, 1.2], [1150, 0.25, 2.5]], "less": 0.6, "loud": 0.45,
  "note": "The click of the wheel, of the Game and of Sing, made from a formula, not from a recording: noise [how much, gone in ms], tones [Hz, how much, gone in ms], each sample less so much of the one before, loud of all there is. js/click.js; main/click.c has the same"
 },
 "view": { "pages": 0.25, "note": "The web app's round screen. Its size is shared/settings.js view_size; nothing shows outside it, and every screen is in the same one, as on the puck. pages: how much smaller a dense page, one with more on it than the device has on any, writes, a power of its zoom" },
 "map": {
  "sizes": { "small": [0.4, 0.267], "medium": [0.48, 0.36], "large": [0.58, 0.46] },
  "least": 0.267,
  "words_least": 0.22,
  "lines": 3,
  "alike_most": 0.311,
  "alike_step": 0.143, "step": 0.143, "step_least": 0.04, "step_inside": 0.52, "step_give": 0.022,
  "leads": 1.1,
  "leads_note": "On a page whose first circle is the next step: at least so much bigger than any other there",
  "fall": { "time": 0.5, "bounce": 0.25, "gap": 0.014, "apart": 0.08, "enter": 0.62, "calm": [1, 3], "calm_at": 0.8, "most": 3, "steps": 240, "rounds": 12 },
  "way": { "ms": 1280, "turn": 0.12, "round": 0.46, "flat": 0.82, "leave": 0.5, "edge": 0.5, "drop": 0.38, "go": 2.6, "cover": 0.62 },
  "again_ms": 320,
  "drop_ms": 760,
  "fade_ms": 200,
  "home_ms": 900,
  "saver_r": 0.32,
  "inside": 0.34,
  "eyes": 0.15,
  "wide": 1.1,
  "out": 0.04,
  "finger": { "start": 0.06, "near": 0.08, "sure": 0.12, "quick_ms": 350, "go": 0.33, "back": 0.25, "flick": 1.1, "flick_back": 0.6, "arc_px": 22, "low": 0.35, "low_page": 0.58, "slant": 0.55, "foot": 0.82 },
  "note": "The map of circles. Lengths are parts of the circle's radius, from its middle. A screen's circles that open the next screens peek in from the edge (shared/menu.js edge, their weight), the rest lie inside it. sizes: an edge circle's radius and how far it peeks in, for General > Developer > Simulator, both times its weight, never less than least in. arc: the circle the screen was opened from, on the side where it stands. fall: how they find their places, always the same ones: gravity for a fall of time seconds across the glass, one after another, apart seconds between two, gap left between them, enter radians left or right of the top, calm the drag before and after calm_at. A tapped circle grows from its place until it is the glass, cover times its size, in move_ms, and the old screen moves and grows with it ; going back, the arc's circle comes to the middle, cover_back times the glass, and pushes the screen out by push. On the way its own rounded edge hides what is under it, and becomes the screen's. Only then  the arc and the edge circles push in, out[0] and out[1] from outside the glass, in edge_ms, and the circles inside drop in within drop_ms; a page's own contents fade in within fade_ms. For the screensaver the circles at the edge let go of it and shrink to at most saver_r, and glide back in home_ms at a touch. cover and cover_back are a little more than the glass, so that no thin ring of the old screen stays round it while it comes to rest. wide: on the web every screen of circles has this share of the smaller of the width, 480 px and 0.62 of the height, and never more than the window. back_low: 1 puts the arc back at the bottom of every screen and nothing else there, 0 on the side where that circle really is. inside: the share of the glass that the circles inside take together, their radii squared; they get smaller where the screen's name needs the room. eyes: his eyes in the middle of Home. finger: a drag starts after start; a circle goes along with the finger from there on and can be thrown, but lower than foot, the strip at the very bottom, a finger that goes up is the page's and goes back, whatever circle lies there, while a tap or one sideways is the circle's; past go of the way (back for Back), or with a flick faster than flick ways a second, it finishes by itself"
 },
 "picker": {
  "frame": "none",
  "gap": 10,
  "off": {
   "size": 30,
   "background": "transparent",
   "colour": "#FFFFFFD9",
   "font_px": 12
  },
  "on": {
   "size": 40,
   "background": "#5A5F6ACC",
   "colour": "#FFFFFF",
   "font_px": 13,
   "mark": "x"
  },
  "labels": [
   "0.5",
   "1"
  ],
  "in_marble": { "step": 31, "size": 30, "font_px": 13, "name_y": -0.36, "y": 0.14, "why_y": 0.16 },
  "note": "The only toggle interface: like the iOS camera zoom picker; 0.5 on the left, 1 on the right, plain numbers, no frame or pill; the tapped one gets a grey circle and an x (0.5x, 1x): unselected is a plain number, selected is the number with a mark in a grey circle; tap moves it"
 },
 "dome": {
  "is": 3,
  "edge": 7.5,
  "edge_most": 0.089, "word_air": 0.008,
  "lit": [-0.15, 0.35],
  "away": 1.4,
  "screen": { "from": 0.82, "shine": 0.92, "width": 0.035, "tight": 5, "all": 0 },
  "pale": { "from": 0.82, "shine": 0.9, "width": 0.035, "tight": 3, "all": 0.6 },
  "dark": { "from": 0.82, "shine": 0.9, "width": 0.035, "tight": 3, "all": 0.6, "up": 0.3 },
  "dark_below": 0.5,
  "code_clear": 0.01,
  "code_soft": 0.05,
  "steep": 0.97,
  "light": [-0.6, -0.8],
  "strengths": [0, 0.3333, 0.6667, 1],
  "up": 0.17,
  "down": [0.06, 0.24],
  "top": 0.985,
  "deeper": 0.5,
  "rich": 0.35,
  "least": 0.07,
  "warm": 0.7,
  "note": "word_air: so far inside that edge a circle's words stay, in parts of the glass's radius. Every circle shaded so that it looks curved, like a pin badge: the round screen round its rim (glass), each marble (marble) and each coin. Every edge is edge per cent of its own circle's width, but no wider than edge_most, in radii of the screen: an arc is part of a very big circle, and 7.5% of that was nearly all of the arc that shows, with the highlight right through its name. With e the share that comes to, from is 1 - 2e, and the highlight keeps its place in the edge, with q = 2e / (1 - from): shine 1 - (1 - shine) q, width times q. screen is the round screen's own rim; pale and dark are all other circles, lightness below dark_below being dark: one curve for both (on the dark ones, which had only a thin ring all round up to 1.1.430), but a dark one's light tone goes up by its own up, so that its highlight is as easy to see. The highlight shows only where a circle faces the light (lit: from where to where that begins, 1 straight toward it; all: how much of it is there all along that half), or its light side would have a dark band outside the highlight, a groove and not a raised edge. away: how fast the deep tone comes on the side that faces away. Where an edge is so wide that it would reach an address's code, it fades out in a band of code_soft round it, code_clear away. The shade is always the circle's own color, lighter toward the light and deeper away from it, never black over it, which looked hollow on light screens. Lengths are parts of the radius. from: where the curve starts, for the glass outside the corners of an address's QR code (0.81); shine, width: the highlight's ring; steep: how far round the curve goes at the rim; light: where it comes from; tight: how short the highlight is; strengths: for General > Advanced > Dome 0 to 3. The two tones, in OKLab lightness: up, down (the second part grows with the color's own lightness); top: no color gets lighter, and deeper: how much of what is missing there goes to its deep tone; rich, least: how much color a deep tone keeps; warm: how far it leans toward its strongest part. Off is the soft shade marbles had before. Not over a code that fills the screen, and not with Flat look"
 },
 "icons": {
  "style": "plain line",
  "stroke": 1.6,
  "colour": "the card's writing colour",
  "close": "X with no circle"
 },
 "scan_view": {
  "shape": "circle",
  "centre": "the circle's centre",
  "diameter": "min(circle radius x 1.25, screen width - 24, screen height x 0.5)",
  "show": [
   "camera picture",
   "outline round a found code",
   "front/back camera button at the bottom middle, grey circle when the front camera is on"
  ],
  "never": [
   "square guide",
   "text",
   "lens buttons: the scanner starts on 1 and, if nothing is read in 4 s, tries 0.5 once, then stays; the front camera never swaps"
  ],
  "messages": "under the circle, not in the window"
 },
 "moves": {
  "faster": 1.25,
  "note": "One number for how fast one screen turns into the next, puck and web: every time below that is part of it is divided by this (map move_ms, edge_ms, drop_ms and fade_ms, zoom, bottom_arc rise_ms and delay_ms).: 1.25 is a fifth less time. Not the opening, and not the screensaver"
 },
 "zoom": {
  "open_ms": 330,
  "back_ms": 560,
  "back_ease": "in-out",
  "timing": "Going Back, the zoom out should be a bit smoother and less fast: it starts and ends gently (3t^2 - 2t^3) and takes back_ms; it was 320 ms, fastest at its first moment. The same on the web and the puck",
  "pinch": "zooms round the point between the fingers and follows them",
  "release": "stays where it was left, no snap back",
  "pan": "one finger on empty space moves the view",
  "steady": "a pinch never opens a screen and nothing jumps; the camera stays on while pinching",
  "back": "let go below 0.6 of full size on a screen past the first and it goes Back, with the Back button's own zoom, from exactly where the view was",
  "reset": "opening a screen or going Back puts the view straight"
 },
 "qr_display": {
  "modules": "base_dark",
  "background": "base_light",
  "quiet_zone": 4,
  "note": "one QR, two at most"
 },
 "long_page": {
  "top": -0.46, "low": 0.74, "title_px": 20,
  "note": "The web app's page with a longer explanation, as Why is Jonemo safe? on About: its text turns as scroll_text says, px, w and step of its read, between top and low, parts of the circle's radius from its middle, under its name, which stands where About's does. On Jonemo it is main/ui.c long_page"
 },
 "scroll_text": {
  "round": 1, "shrink": 0.6, "fade": 1.5, "clear": 0.75, "most": 0.2, "space": 2, "glide": 14,
  "rows": { "mid": -98, "half": 33, "step": 21 }, "hear": { "mid": -32, "half": 62 }, "pad": { "mid": -70, "half": 60 },
  "read": { "px": 22, "lead_px": 24, "rim": 168, "step": 26, "air": 6 },
  "note": "A long text, typed, spoken or read, is a scroll that turns (js/scroll-text.js, main/scroll_text.c): the row in the middle faces the reader and the others lean away over and under it. round: its diameter, in heights of the room it has; 1: it turns away right at the edges, more: it is flatter, and its rows end sooner. shrink: how much smaller a row gets until it is gone, fade: how fast it pales on the way. Every row is as wide as the others before that: the room it has left goes between its letters, and space times as much to every space, so that none of them looks like two, since each one counts for the keys. Only an explanation, which is no key, keeps its letters and spaces as they are, each row in the middle. most: a row that would need more than this between its letters, in heights of the writing, stays as it is, and so does the last row of a line that ends there, which is also the one being typed; such a row begins at the left edge. clear: how far a row may lean, as the cosine, and still be read well: on a page that is only read the first and the last row turn no further than that. glide: how fast, a second, it turns to the row of the next letter. rows, hear, pad: over the keys, while someone speaks, and under a finger on the pad: the middle of their room, half its height and from row to row, px of the 360 glass, the widths are typing's; read: the page that shows a typed text, air: how far its room stays from the title, rim: a row in the middle of it goes that far from the glass's middle on both sides; the others get smaller faster than the glass gets narrower. The web app's field has its place in js/circle.js layoutEditor"
 },
 "scroll": {
  "fade": 34, "drag": 4.5, "page": 0.75, "catch": 44,
  "note": "A text longer than its area (js/circle-scroll.js). fade: over how much it goes softly into the page at an edge past which there is more; page: how much of the area a page key goes on by; lengths in the 390 unit"
 },
 "plain_icon": {
  "px": 25,
  "note": "An action that is only an icon beside a code, as on the address screen, with no circle and no name. px: its size in the 390 unit"
 },
 "order": {
  "bounce": { "roof": 0.23, "period_s": 1.5, "side": [0.16, 0.5], "tap": 1.35 },
  "cols": 23, "px": 16, "line": 1.35, "y": -0.46, "h": 0.38, "w": 1.4, "note": 0.03, "tried": 0.05, "shown": -0.12,
  "about": "bounce: while stories are tried, Stop never stops bouncing, as on the screensaver, but calmly: never higher than roof, in radii under the middle, so that the count and its bar stay in sight, period_s from one bounce to the next, side the least and the most of its speed that goes sideways, and a tap counts up to tap times its radius. The order of a hidden wallet, typed or shown: rows of eight numbers, each two wide and one apart, so 23 letters of one width, and 3 and 23 line up. px: at least 16, or a phone zooms into the field; y, h, w: the field, in radii of the screen; note: where what is wrong with it is said; tried: his eyes over the bar with the count; shown: the first row on the page that says to write it down"
 },
 "keyboard": {
  "least": 120, "edge": 8, "speed": 12,
  "note": "While something is typed on a phone, its keyboard covers the lower part of the window. The round screen moves up, and gets smaller where it must, until the text and the circles under it are in what is left. least: a window this much shorter has a keyboard on it; edge: the least room to its edges, in px; speed: how fast it gets there"
 },
 "page_name": { "top": -0.611, "low": -0.389, "air": 0.067, "note": "air: what stands under it, switches and lists, begins so much lower for the room between it and his eyes. Where the name of a page begins, in radii of the glass from its middle, on every page alike: right under his eyes, which stand at the top. low: where something comes in from above, and he stands under it. Only the first screen, the clock and his show have him in the middle, and no name" },
 "clear": {
  "gap": 3, "step": 0.94, "least": 34, "tries": 14,
  "note": "Circles never come to rest on a text. Where they would, they get smaller by step until they rest clear of it, gap away, but never below a radius of least; one that a finger left there glides back to where it was. Lengths in the 390 unit"
 },
 "story": {
  "pair": ["#3FD6C8", "#06332F"], "other": "Citrus",
  "pair_note": "The story's screen has two colors of its own (previews/story-screen-colors.png): the page and its writing, and they change places when Dark mode is switched, as every pair does. The bottom arc and the circle that takes the story have them the other way round, the one for another story is other, a color of the palette. With a palette of one's own the screen has the color of the circle that leads there, as all others do",
  "wrap": "balance",
  "line_height": 1.3,
  "gap": 0.85, "px": [20, 18], "top": 68, "low": 0.5, "use_r": 47, "other_r": 43,
  "gap_puck": 0.5, "bare": 24, "row": { "y": 0.41, "air": 0.085, "pair": [-0.33, 0.36], "ends": 0.6, "hint_px": 18, "hint_w": 1.02, "apart": 0.045, "times": 3, "wait_ms": 700, "slide_ms": 320, "stay_ms": 4000 },
  "swap": { "move_px": 7, "tap_ms": 460, "through": 3, "dim": 0.8, "dim_speed": 16, "wide_speed": 12, "mark": { "side": 0.17, "half": 0.6, "round": 0.7, "fill": 0.14, "line": 0.7, "line_px": 1.3, "tap": 12 } },
  "bare_note": "No name stands on it, only the text. bare: how much higher it begins on the device, in pixels, with On every page at Off, when nothing stands over it. row: one row right over the next step, its middle at y, air: from it up to the text. Its signs are flat ones, in the app Another and Copy at pair, on the device Another alone in the middle. Now and then a hint comes in between: the signs lose their names and go to the ends, and it goes again after stay_ms. Tap a word to change it: over the first times poems and stories. What another tap does: once a word is marked, once for each text. hint_w: the widest it gets, apart: from a sign to it",
  "swap_note": "A swipe on the story always scrolls it. A tap on a word marks it with a plate round it (mark, in letters: side and half: how far past the word, round: its corners in halves of its height, fill and line: how much of the page's ink shows, tap: px that a tap may move), and only the marked word changes, where it stands. Another tap on it puts another one there at random, which rolls in within its row in tap_ms, past through others. A finger that moves up or down on it rolls through all that fit, on the carousel, at the size of the story: the other rows go dim by dim meanwhile. hint, only on the puck: where the line that says so stands, two rows, px of the 360 glass. The rows stay broken where they were, and the word's room grows and shrinks softly at wide_speed",
  "note": "A line of the story too long for its row is split into rows of about equal length, never at the last word that fits; its rows sit tight, and a gap under it marks a real new line. line_height and gap are parts of the writing's size; the puck has less room, so its gap is gap_puck"
 },
 "palette_dots": {
  "pick_r": [38, 50], "pick_coin": 8,
  "y": -0.5889,
  "r": 0.03,
  "on": 0.046,
  "gap": 0.105,
  "room": 1.2,
  "big_r": 0.4111,
  "big_y": -0.0889,
  "words_y": -0.7278,
  "buttons": [0.27, 0.42],
  "note": "My colors: every color of the palette as a dot in its own color over the big one, the one shown bigger; in parts of the circle's radius, y from its middle, gap from one to the next, smaller when all of them need more than room. Swipe sideways or tap a dot for another. big_r, big_y: the big color, which opens the globe (task 17); words_y: Color 1 of 10 over the dots; buttons: + and - under it, how far to each side and how low. They took the place of two arrow buttons"
 },
 "quick": { "from": 50, "note": "The sheet that comes from above, over every page, with Settings on it: one pull brings all of it, one up puts it away. from: on every page but Home a finger brings it that starts so near the top, in pixels of the 360 glass, and goes down. Where Settings has nothing to go back to (shared/menu.js sheet) nothing comes" },
 "slider": { "line": 0.03, "knob": 0.066, "knob_held": 0.09, "faint": 0.3, "px": 15, "word_gap": 0.1, "reach": 0.16, "still": 0.03, "pace": 14,
  "note": "A slider on the round screen (js/circle-slider.js), in radii: line, how thick; knob, its round end, and under a finger; faint, the part it has not reached; px, its words; word_gap, from it to them; reach, how far beside it a finger still is on it; still, less than this is a tap; pace, how fast the knob goes to where a tap sent it." },
 "edges": { "size": [0.3, 0.65], "deep": [0.17, 0.53], "gap": 0.1,
  "note": "The circles that peek in from the edge. size: how big they are at the least and at the most, deep: how far in they come, both in radii and times each one's weight, at edge_size and edge_deep 0 and 100; what was Large until 1.1.481 is 80. gap: how far apart they stand at edge_gap 100" },
 "pull": { "most": 24, "gap": 0.1, "fill": [0.6, 1.4],
  "note": "General > Developer > Simulator, beside motion and edges. most: how hard two circles that touch draw each other at Attraction 100, in radii a second squared, less and less until Pull reach, which is in hundredths of a radius; gap: how far apart they lie at Gap 100; fill: how big the ones inside are at Size 0 and 100, 1 at 50" },
 "sim": { "glass_flat": 12, "title_y": -0.83, "title_px": 15, "x": -0.15, "y": -0.49, "len": 0.66, "reach": 0.09, "name_y": -0.65, "name_px": 17, "apart": 0.95, "dim": 0.75, "pace": 12, "dots_y": -0.38, "dot": 0.055, "dot_r": 0.012, "dots_touch": 0.14, "px": 15, "clear": -0.36, "clear_beside": -0.7, "inside": [0.17, 0.22], "thin": 0.5, "beside_px": 230, "beside_len": 0.8, "beside_row": 0.17, "beside_word": 0.078, "beside_fit": 0.066, "reset": [0.49, -0.54], "beside_reset": 0.2, "sign": 0.13, "sign_up": 0.045, "sign_word": 0.075, "sign_px": 15, "sign_reach": 0.13, "toss_ms": 650, "toss": 0.8, "toss_least": 0.12, "push": 2.2,
  "note": "General > Developer > Simulator. glass_flat: with Flat look a circle has no edge to show, so at least so many per cent of it stay. toss: so much of the way up to the settings the circles are tossed after a change of how they move, toss_least at the least, at most one time in toss_ms; push: how fast sideways, in radii a second, for Glide. One setting at a time over the circles: name_y, y, len: its name and its slider; apart: from one name to the next; dots_y, dot, dot_r: which of them it is; a finger may swipe there too, dots_touch round them. beside_px: with so much room left of the round screen all of them stand there, beside_row apart, their words no bigger than beside_fit of a slider's length. clear, clear_beside: as high as the circles may come; inside: how much of the glass they take together, over the settings and beside them, so that Size has room to both sides. reset: Defaults" },
 "sharp": { "slow_ms": 24, "frames": 40, "gain": 0.85, "less": 2, "rest_s": 0.35,
  "note": "The web app draws with every dot the screen has (js/circle.js sharpStep). Where so many frames in a row take longer than slow_ms each while things move, it tries less of them, that many to a point: is a frame then not quicker than gain of what it was, the dots were not the reason and all of them come back for good; otherwise it draws with less while things move, and with all of them again rest_s after they have come to rest" },
 "sheet": { "drop_ms": 440, "lift_ms": 340, "give": 0.028, "give_ms": 260, "eyes": 0.7, "falls": 0.5, "shade": [0.13, 0.55], "catch": 0.4, "from": 0.35, "go": 0.4, "back": 0.1, "flick": 0.8, "flick_back": 0.3, "slant": 0.7,
  "note": "Every move from one screen to another: a page is a stiff sheet as big as the glass that hangs over it. A new one drops in from above, over the one that is there, which stays where it is, and gives once as it lands; Back lifts it off again, and the one under it is there as it was left. The bottom arc and his smile are on the glass and stay where they are: they take the colors of the sheet as its edge goes past. A finger from the upper half of Home pulls Settings down, and one that goes up on any page pushes that one up. eyes: he lies under the sheet as the rest of the page does; from there on, nearly down, it has him at its own top. drop_ms, lift_ms: the whole way, falling and going up, quicker and quicker; give, give_ms: how far it comes up again when it has landed, a part of its way, and for how long; falls: how far down it is when its circles begin to fall; shade: how far the shadow under its edge goes, in radii, and how dark it is. from: a pull starts above that, in radii under the middle; catch: after so many radii the edge is under the finger; go, back: past that much of the way it goes on by itself when it is let go, down and up; flick, flick_back: or that many ways a second; slant: how straight up or down a finger has to go" },
 "grow": { "in_ms": 420, "back_ms": 340, "word": 0.24, "page": [0.18, 0.5], "drops": 0.8, "none": ["settings"],
  "note": "A page that a tapped circle opens is that circle, grown: it starts where the circle is, in its colors, and gets as big as the glass, over the page that is there, which stays where it is; the page's own ground and words come in it, as large as it is. Back is the same way again, into the circle it came out of, and a finger that pushes up leads it there. in_ms, back_ms: the whole way; word: how far on the way its own word is gone; page: from where to where its color gives way to the page; drops: from there its circles fall. none: pages that are pulled from the top come as a sheet instead (sheet)" },
 "avatar": {
  "name_y": -0.86, "name_px": 0.122, "beside_px": 0.072, "beside": 0.52, "gap": 0.115, "style_y": -0.725, "style_px": 0.076, "arc_r": 1.82, "arc_y": -2.455, "shade": [8, 0.11, 0.45, 0.26], "words_y": 0.595, "words_h": 0.146, "words_px": 0.074, "side_x": -0.76, "side": [-0.06, 0.33], "ends": 0.19, "dot": 0.2, "hold_ms": 360, "hold_low": 0.5, "random": [-0.76, -0.4], "random_r": 0.06, "random_px": 0.064, "random_w": 0.2, "side_peek": 0.45, "beside_side": 0.82, "use_off": 0.55, "use_px": 0.092, "used_s": 2.6, "used_px": 0.07, "used_w": 1.06, "whole_s": 1.8, "row_s": 4,
  "note": "Settings > Avatar > Create another avatar (task 27), in parts of the circle's radius from its middle: the row of parts in the top arc (arc_r wide, its middle at arc_y; shade: in so many steps, so wide, its edge gets darker by so much and its shadow falls on the page, so dark): the chosen one name_px, those beside it beside_px and as faint as beside, gap between them, and under it its style, which it is of how many; the words of what up and down changes just over the bottom; the colors, dot apart, or the slider at side_x, from side to side, and ends more at each end. hold_ms: a finger that rests so long, higher than hold_low, picks him up. random: where the sign that makes everything about him new stands, random_r its size, random_px its word, random_w how far round it a tap counts; use: across from it the circle that peeks in at the right edge (side: r, y) and takes him for the screensaver, side_peek how far in it shows, beside_side how big he is beside it, use_px its word, use_off how much of that shows when he is there already; a swipe that starts on it goes to the page; used_s: so long it says that he is, in the style's place, used_px and at most used_w wide; whole_s: how long all of him shows then, before his face; row_s: with Moves, how long the row at the top stays once the finger is gone"
 },
 "swap": {
  "r": 0.69, "ring": 0.27, "tray": 0.25, "gap": 0.012, "seam": 0.006,
  "hub_r": 0.152,
  "person": 0.123, "person_least": 0.012, "name_least": 0.038, "coin": 0.12, "between": 0.012, "held": [0.13, 0.15],
  "slots": [2, 100], "wheels": 6, "waiting": 12,
  "palette_order": [0, 1, 4, 3, 5, 2, 6], "hue_from": 4, "light": [0.9, 0.82], "chroma": 0.068, "ink": [0.27, 0.05], "tints": 12, "tint_light": 0.86,
  "coins": [["btc", 0.001], ["eth", 0.01], ["sol", 0.1], ["ltc", 0.01], ["xrp", 1], ["xlm", 1], ["doge", 1]], "steps": [1, 2, 5, 10, 20, 50, 100, 200, 500, 1000],
  "names": "You Dad Mom Maya Noam Eli Tom Lena Omar Ruth Sam Nina Leo Gal Ida Max Zoe Ben Tal Eva Ron Mia Ari Joy Kai Liv Uri Amy Dan Yael Ivo Fay Roy Sol Tess Ned Pia Guy Orly Jon Ada Cy Rina Hugo Bea Alex Shir Finn Uma Theo Carl Dina Ezra Flo Greg Hana Igor Jill Kobi Lior Moe Nora Otis Paz Rex Sara Tova Udi Vera Wes Xena Yoni Zev Abe Bella Cleo Drew Ella Fred Gina Hank Iris Jade Kim Luca Mira Nate Olga Pete Quin Rosa Seth Tina Ugo Val Will Yara Zack Anna Bob",
  "one_ms": 1150, "most_ms": 6000, "split_ms": [100, 450], "fade_ms": 600, "flick": 0.25, "settle": 11,
  "any_turns": [5, 10], "turns_per_speed": 2, "swipe_s": [2.2, 7], "fastest": 6, "more_until": 0.6, "sure_ms": 110, "sure": 0.1, "out": 2.2, "rests": 0.35, "free_s": 2.5, "quiet_s": 2.5,
  "dial": { "x": 0.84, "y": -0.03, "size": 0.72, "wide": 0.25, "word_y": 0.075, "px": 0.062, "tap": 0.09 },
  "help": [0.6, 0.6], "help_r": 0.062, "help_px": 0.068, "help_s": 4.2, "hand": 0.12,
  "note": "The swap tray (js/circle-swap.js, main/swap.c, main/tray_ui.inc). Lengths are parts of the circle's radius. r: the whole of it, always this size however many slots there are; ring: how deep the people's part is, which turns; tray: how deep the part inside it is, with what each slot puts in; gap, seam: between the two, and between slots. person, coin: the biggest a coin gets, person_least the smallest a person does, name_least the smallest with a name on it. slots, wheels, waiting: the least and most slots, the most trays, and how many people wait in view at a time; the most clicks are one less than the slots. palette_order: which colors of the palette the first slots take; with more than that they go round the circle of colors, light and chroma as OKLCH, every second one a little deeper, ink their writing, and their rounded edge takes the nearest of tints colors. coins, steps, names: samples; steps go from one power of ten to another. one_ms, most_ms: a spin of one click, and the longest by the button; split_ms: when what landed comes apart, and when each part has reached its person; fade_ms: the tray takes the slots' own colors again. flick: turns a second, and slower than that a finger's turn is no spin; any_turns: any number by the button is so many times the slots, from and to; turns_per_speed: a swipe goes round at least so often for each turn a second it had, and chance adds up to one more; swipe_s: how long that takes at the least and most; fastest: turns a second; more_until: after this part of a spin a swipe adds nothing. sure_ms, sure: on a person, a finger that has gone so far along the ring within that time turns it, any other takes hold of them; out: how fast one must fly at the circle above to go out; rests: slower than that it has come to rest; free_s: the longest it flies; quiet_s: then nobody moves any more. dial: the numbers at the sides, on the one carousel, size times as big; word_y, px: the word under them. help: where the ? is, how big, its letters, and how long each part of it shows; hand: his hand there"
 },
 "globe": {
  "x": 0, "y": -0.1111, "r": 0.6889, "core": 0.5,
  "ring": { "r": 0.0611, "w": 0.0167 },
  "slide": { "r": 0.8444, "w": 0.0667, "line": 0.0111, "line_ink": 0.28, "from": -48, "to": 48, "knob": 0.0778, "near": 0.7444, "reach": 62 },
  "lit": 0.42, "deep": 0.5,
  "drag": 1.5, "tap": 0.0333, "still": 0.022, "fastest": 10, "turn_ms": 550,
  "note": "The color globe behind My colors' big color. The page has the color that is yours, the one in the ring in the globe's middle. Lengths are parts of the circle's radius, from its middle. r: the globe at its most vivid; at gray it has shrunk to core of that, since the way inward is a smaller globe. slide: the arc at the right edge, vivid at the top (from) and gray at the foot (to), in degrees; line, line_ink: the line round it, and how much of the writing's color it has; near, reach: where a finger takes it, past near from the middle and within reach degrees. lit, deep: how far the globe's own rim goes toward white and black, times the shading's amounts. drag: how fast a spin slows, a second; tap: a finger that moved less brings the color under it to the middle, in turn_ms; still, fastest: radii a second below which a spin stops, and the fastest"
 },
 "top_area": {
  "stop": -0.58, "down": 1.03, "edge": 0.175, "much": 0.85, "lean": 0.28, "shadow": [0.1, 0.5, 2.2], "fade": [0.333, 0.944],
  "note": "The area at the top of a page, one part everywhere (js/circle.js topArc; on the puck main/ui.c): the lower end of a big circle that lies on the page, as big as the bottom arc's (bottom_arc.r). In radii of the screen from its middle. stop: how far down its lowest point is where it stands by itself, down: all the way down. Its edge is rounded by the part that rounds every circle (dome), but edge wide and much of its strength, and its shades are those of its color with lean of the page's color in it. shadow: only outside, on the page: how wide, how dark at the edge, and by which power it falls off. fade: from there to there on its way all the way down the shade at its edge goes and the glass's own comes in its place. With Flat look one plain color"
 },
 "turn": {
  "s": 0.7, "pages": ["addressback"], "low": 0.04, "dark": 0.45,
  "note": "A page that has a back turns over like a coin, round its upright axis: s seconds, half way the other side is there; a finger that swipes up turns it back. pages: the backs. low: how much lower it gets half way, dark: how much darker. js/circle.js turning, main/film.c"
 },
 "bottom_arc": {
  "r": 1.39,
  "top": 0.72,
  "gone": 1.3,
  "rise_ms": 700,
  "delay_ms": 120,
  "word_fade": [
   0.35,
   1
  ],
  "word_px": 19.5,
  "word_steps": [15, 13, 12],
  "alike": 26,
  "nearer": 0.14,
  "wait_ms": 800,
  "zoom_in": 0.2,
  "zoom_out": [0.5, 0.95],
  "zoom_note": "The whole circle of the next screen's arc grows with the tapped marble, of the same proportions as on the screen, fading in over the first zoom_in of the way; what lies outside the marble goes over zoom_out where the marble doesn't fill the whole screen (the web), and past the glass on the puck. The arc is then already in its place and only what stands in it fades in. Back runs it the other way",
  "edge_note": "no line of the screen's own colour between an arc and the rim (there was one, from 1.1.402 to 1.1.421), on the puck and the web.",
  "note": "No page has it at rest: the way back is the home bar (home_bar). It comes up only while a coin is held that can be let go over it, and turned over it is the top arc of Addresses. top is also how far down a page has its own things. r is its radius and top where its top sits below the circle's centre, both as parts of the circle's radius (250 and 312 on the puck's 180 circle). It slides up over rise_ms after delay_ms, easing out; where it leads fades in over word_fade of the rise: the page's name, in the middle of the part that shows, and nothing else (no arrows, and no Welcome on Home, which has no arc). It is the screen's writing colour, with the screen's colour on it, clipped to the circle, and marbles rest on it. One size on every screen, exactly the same everywhere, the size Sound test had, so no screen sets its own. gone: where its top goes on the way to a page without one (Game, Sing, iPod), out of sight."
 },
 "hand": {
  "open": [[-0.46, -0.04], [-0.524, -0.281], [-0.598, -0.575], [-0.478, -0.708], [-0.308, -0.653], [-0.225, -0.362], [-0.148, -0.136], [-0.13, -0.453], [-0.119, -0.807], [0.038, -0.905], [0.192, -0.802], [0.19, -0.447], [0.196, -0.116], [0.36, -0.571], [0.527, -0.619], [0.639, -0.486], [0.561, -0.216], [0.515, 0.25], [0.37, 0.54], [0.08, 0.655], [-0.18, 0.6], [-0.38, 0.45], [-0.824, 0.117], [-0.833, -0.05], [-0.683, -0.126], [-0.45, 0.02], [-0.46, -0.04]],
  "shut": [[-0.35, 0], [-0.335, -0.07], [-0.3, -0.13], [-0.25, -0.18], [-0.19, -0.213], [-0.125, -0.23], [-0.06, -0.236], [0, -0.236], [0.06, -0.247], [0.12, -0.245], [0.185, -0.229], [0.255, -0.197], [0.32, -0.152], [0.375, -0.105], [0.422, -0.052], [0.462, 0.04], [0.488, 0.15], [0.496, 0.259], [0.333, 0.555], [0.052, 0.644], [-0.215, 0.54], [-0.392, 0.333], [-0.585, 0.096], [-0.614, -0.111], [-0.466, -0.17], [-0.289, 0.052], [-0.155, 0.185]],
  "point": [[-0.303, -0.185], [-0.289, -0.629], [-0.274, -1.043], [-0.17, -1.147], [-0.067, -1.043], [-0.059, -0.629], [-0.052, -0.215], [0, -0.236], [0.06, -0.247], [0.12, -0.245], [0.185, -0.229], [0.255, -0.197], [0.32, -0.152], [0.375, -0.105], [0.422, -0.052], [0.462, 0.04], [0.488, 0.15], [0.496, 0.259], [0.333, 0.555], [0.052, 0.644], [-0.215, 0.54], [-0.392, 0.333], [-0.585, 0.096], [-0.614, -0.111], [-0.466, -0.17], [-0.289, 0.052], [-0.155, 0.185]],
  "folds": [[[0.081, -0.007], [0.111, 0.141]], [[0.259, 0.052], [0.259, 0.185]]], "line": 0.115, "size": 1.36,
  "note": "His hand, everywhere he has one: a few lines of a pen with round ends. The same outline point for point in three poses, open, shut and pointing with one finger (number 4 of puck-firmware/docs/hands.cjs), so that any of them turns into another; folds: the two small lines between his fingers, there as it shuts. In units of the hand, its fingers up, the thumb on its less side. line: how thick, in the same units; size: in his show, how many radii of an eye a unit is"
 },
 "arc_pad": {
  "on": 0, "top": 0.6, "held_top": 0.5, "grow": 14,
  "hard": 8, "dry": 3, "seconds": 6, "fastest": 40, "adds": 0.7, "catch_s": 0.25, "brake": 34, "start": 0.041, "up_by": 1.2, "spring": 13, "land": 0.6, "ease": 9, "page": 0.85, "nudge": 0.05,
  "room": 0.03, "inset": 0.085, "corner": 0.088, "half": 0.145, "deg": 17, "line": 0.017, "faint": 0.28, "name_px": 13, "side": 0.33, "up": 0.34, "down": 0.64, "fade_ms": 220,
  "note": "The pad in the bottom arc, on every screen that has something to move: a long text, a list, a carousel. A finger on it moves that, any way it goes there, and it runs on with the weight he asked for. on: 0 leaves the arc plain everywhere. Lengths are parts of the circle's radius, times are seconds. The arc has three heights: bottom_arc top where it is only tapped, top here with a pad, held_top while a finger moves on it, and it goes from one to the next at the rate grow. The arrows (previews/pad-shallow.png, B; 'two arcs parallel to these two arcs. So we use those arcs to create our arrows'): the arc's own shape, inset inside its edges; left and right are its corners, corner long; up and down have their points on it, half to each side, deg shallow; line thick. One that is at its end is faint, one for a way nothing moves is not there. A tap: beyond side to the left or right, or in the upper or lower part of the arc (up, down: parts of its height), one step that way, for a text page of what shows; on the name, and wherever no arrow is, Back. name_px: the page's name at most; room: how far circles with a place of their own move up while the arc is taller. How it moves: hard: a good, quick flick, in radii a second, which keeps it going seconds long; dry: how much of the slowing comes with its speed; fastest: however often it is flicked; adds: a flick the same way within catch_s keeps this much of the speed it had; brake: how fast a finger stops it; start: a finger moved less is a tap; up_by: where nothing goes up and down, a swipe goes up when it goes up this many times as far as sideways, and is then Back; spring: how it gives at an end, nudge: a tap there; land, ease: over things that stand one by one it stops on one"
 },
 "face": {
  "eye_px": 15,
  "eye_y": 45,
  "top_gap": 13,
  "room": 54,
  "apart": 1.2,
  "edge": 0.0667,
  "pupil": 0.45,
  "look": 0.42,
  "tops": { "brow": 2.3, "lash": 1.45, "eye": 1 },
  "bottoms": { "mouth": 2.9, "nose": 1.45, "eye": 1 },
  "brow": { "y": -1.5, "y_lash": -1.6, "in_x": 0.72, "out_x": 0.82, "arch": 0.26, "out_y": 0.1, "w": 0.27, "lift": 0.75, "tilt_in": 0.55, "tilt_out": 0.35, "shut_y": 0.15 },
  "lash": { "at": [0.1, 0.5, 0.92], "len": [0.2, 0.26, 0.31], "open": [0.16, 0.19, 0.21], "r": [0.06, 0.032], "turn": [0.72, 1], "line": 0.1 },
  "nose": { "y": 1.06, "r": 0.225 },
  "mouth": { "y": 2.1, "y_nose": 2.4, "bend": 0.62, "w": 0.18, "open_up": 0.35 },
  "rest": { "bl": 0, "br": 0, "mw": 0.75, "mc": 0.35, "mo": 0 },
  "asleep": { "bl": -0.2, "br": -0.2, "mw": 0.3, "mc": 0.1, "mo": 0.12 },
  "small": { "r": 0.62, "look": [-0.35, 0.35] },
  "on_light": { "line": 0.1, "line_min": 1.3 },
  "moods": {
   "hear": { "bl": 0.35, "br": 0.35, "pr": 0.52, "mw": 1, "mc": 0.35, "wave": 0.13 },
   "work": { "px": 0.75, "py": -0.86, "bl": 0.1, "br": 0.5, "mw": 0.5, "mc": -0.1, "mx": 0.45 },
   "good": { "py": -0.54, "pr": 0.38, "bl": 0.3, "br": 0.3, "mw": 1.15, "mc": 1, "mo": 0.5 },
   "care": { "bl": 0.2, "br": 0.2, "tilt": 0.5, "pr": 0.36, "py": 0.21, "mw": 0.8, "mc": -0.55 },
   "calm": { "bl": 0.1, "br": 0.1, "mw": 0.7, "mc": 0 },
   "huh": { "bl": -0.25, "br": 0.55, "px": -0.32, "pr": 0.4, "mw": 0.22, "mc": 0, "mo": 0.32, "mx": 0.1 }
  },
  "self": { "faces": [[0.6, { "mw": 0.95, "mc": 1 }], [0.4, { "mw": 0.5, "mc": 0 }]], "every_ms": [5000, 12000], "for_ms": [1800, 3500], "ease": 5 },
  "follow": 11,
  "title_gap": 20,
  "bar": { "y": 56, "h": 58, "low_h": 44, "eye_px": 11, "room": 46, "face_w": 5.3, "pad": 26, "gap": 7, "word_px": 14, "line": 1.5, "ring": 3, "ring_rest": 0.35, "speed": 8, "hold_ms": 2600, "edge_gap": 6 },
  "note": "His face. Everything but the first four is in radii of an eye from its middle, down being more; the drawing is docs/faces-preview.html's face(). eye_px is an eye's radius and eye_y its middle from the circle's top, both in the 390 (web) and 360 (puck) unit; with brows or lashes he sits lower, top_gap under the edge, and with a nose or a mouth the eyes get smaller so that all of him fits room. brow, lash, nose and mouth are drawn when their setting is on. bl and br: how high the left and right brow go; mw, mc, mo: how wide the mouth is, how much it smiles, how open. self: with a mouth he now and then does one of faces by himself, each that share of the times, every_ms apart and for for_ms, easing at ease a second. Lashes fan round the open eye and hang from the lid when it is shut. moods: the faces he makes, each the numbers that differ from rest: hear while the puck listens, work while something takes time, good when it went well, calm before something that can't be undone and wherever a page asks and nothing is wrong: neither a smile nor a frown; care only when something failed, huh when a sound was not understood. px, py: where he looks, in parts of look; pr: his pupils; low: cheeks up under the eyes; tilt: brows down (or up) toward the middle; mx: the mouth to the side; wave: the mouth moves. He goes from one face to another at follow a second. On a screen of words he sits over the title, which keeps title_gap from him. bar: what he stretches out into to tell something short, his face and the words in one pill: y is its middle from the circle's top on Home, h how high (low_h where there is less room), eye_px and room his size in it (room in a bar of the full h, less in a lower one), face_w his width in radii of an eye, pad and gap round the words, line its edge, ring the line that fills round it with ring_rest for the part to come, speed how fast it opens, hold_ms how long news on Home stays, edge_gap the least room to the circle's edge. It never covers a title, a marble or anything to read. small: the two eyes in the bottom arc of a screen whose Back leads Home, r in parts of the arrow's height"
 },
 "clothes": {
  "parts": ["tie", "headphones", "hat", "hair", "ears"],
  "contact": {"from":-2.4,"step":0.1,"brow":[null,null,0.17,1.52,1.55,1.6,1.63,1.65,1.68,1.7,1.73,1.73,1.75,1.75,1.75,1.73,1.73,1.7,1.68,1.65,1.6,0.42,null,null,null,null,0.17,0.47,1.63,1.65,1.68,1.7,1.73,1.73,1.75,1.75,1.75,1.73,1.73,1.7,1.68,1.65,1.63,1.57,1.55,1.5,null,null,null],"lash":[null,null,0.8,0.72,0.68,0.72,1.07,1,0.93,0.95,1.18,1.13,1,1,0.97,0.95,0.93,0.85,0.8,0.7,0.57,0.42,null,null,null,null,0.17,0.47,0.63,0.72,0.82,0.88,0.93,0.95,0.97,1,1,1.18,0.97,0.95,0.93,1.02,1.1,0.7,0.7,0.75,0.78,null,null],"hair":[4.4,4.35,4.25,4.13,5.3,5.25,5.2,5.15,5.08,4.97,4.85,4.7,4.4,4.45,4.63,4.8,5.08,5.78,5.67,5.58,5.42,5.2,4.55,4.63,4.7,4.78,4.88,4.97,5.1,5.22,5.38,5.58,5.85,5.7,4.53,4.58,4.63,4.67,4.72,4.8,4.85,4.92,5.03,5.1,5.2,5.33,5.45,4.15,4.17],"headphones":[3.67,3.75,3.83,3.9,3.95,4.03,4.08,4.13,4.17,4.2,4.25,4.28,4.33,4.35,4.38,4.4,4.42,4.45,4.45,4.47,4.47,4.5,4.5,4.5,4.5,4.5,4.5,4.5,4.47,4.47,4.45,4.42,4.4,4.4,4.38,4.35,4.3,4.28,4.25,4.2,4.15,4.1,4.05,4,3.95,3.88,3.83,3.73,3.65],"hat":[1.55,1.65,1.75,1.85,1.93,2,2.05,2.1,2.15,2.2,2.25,2.28,2.33,2.35,2.38,2.4,2.42,2.45,2.45,2.48,2.48,2.5,2.55,2.65,2.67,2.63,2.5,2.5,2.48,2.48,2.45,2.45,2.42,2.4,2.38,2.35,2.3,2.28,2.22,2.2,2.15,2.1,2.05,1.97,1.9,1.82,1.72,1.62,1.5]},
  "px": 21, "edge": 0.17, "room": 126, "half": 0.5, "band": 4.52, "hair": 5.95, "tie_high": 0.95, "tie_free": 0.24,
  "hat": { "hair": 3.5, "brow": 2.8, "lash": 1.95, "eye": 1.55, "high": 2.7, "grip": 2.95, "lift": 0.5 },
  "neck": { "mouth": 3.05, "both": 0.22, "nose": 2.55, "eye": 2.4 },
  "out": { "headphones": 4.56, "ears": 3.9, "hat": 3.1, "hair": 3.62 },
  "layers": [
   {"part": "tie", "kind": "fill", "form": "pair", "tone": "page", "edge": "ink", "pts": [[0.06, 0.42], [0.1058, 0.4018], [0.1531, 0.378], [0.2019, 0.3495], [0.2519, 0.3174], [0.3029, 0.2826], [0.355, 0.2462], [0.4079, 0.2092], [0.4615, 0.1726], [0.5156, 0.1373], [0.5702, 0.1045], [0.625, 0.075], [0.68, 0.05], [0.7235, 0.036], [0.7639, 0.0287], [0.8011, 0.0277], [0.8348, 0.0326], [0.8649, 0.0431], [0.8912, 0.0587], [0.9136, 0.0792], [0.9319, 0.1041], [0.9458, 0.133], [0.9552, 0.1655], [0.96, 0.2013], [0.96, 0.24], [0.9554, 0.2796], [0.9517, 0.3185], [0.9489, 0.3569], [0.947, 0.3948], [0.9461, 0.4325], [0.9462, 0.47], [0.9474, 0.5075], [0.9496, 0.5452], [0.953, 0.5831], [0.9575, 0.6215], [0.9631, 0.6604], [0.97, 0.7], [0.9721, 0.7406], [0.9687, 0.7772], [0.96, 0.8097], [0.9463, 0.8378], [0.9279, 0.8613], [0.905, 0.88], [0.878, 0.8937], [0.847, 0.9022], [0.8125, 0.9053], [0.7746, 0.9028], [0.7337, 0.8944], [0.69, 0.88], [0.6327, 0.8534], [0.576, 0.8243], [0.5198, 0.7931], [0.4644, 0.7607], [0.4099, 0.7278], [0.3563, 0.695], [0.3037, 0.663], [0.2522, 0.6326], [0.202, 0.6044], [0.1532, 0.5791], [0.1058, 0.5574], [0.06, 0.54]]},
   {"part": "tie", "kind": "fill", "form": "whole", "tone": "page", "edge": "ink", "pts": [[0, 0.25], [0.0404, 0.2515], [0.0768, 0.2559], [0.1092, 0.2634], [0.1378, 0.2741], [0.1626, 0.2879], [0.1837, 0.305], [0.2014, 0.3254], [0.2156, 0.3493], [0.2264, 0.3766], [0.234, 0.4074], [0.2385, 0.4419], [0.24, 0.48], [0.2385, 0.5181], [0.234, 0.5526], [0.2264, 0.5834], [0.2156, 0.6107], [0.2014, 0.6346], [0.1837, 0.655], [0.1626, 0.6721], [0.1378, 0.6859], [0.1092, 0.6966], [0.0768, 0.7041], [0.0404, 0.7085], [0, 0.71]]},
   {"part": "hair", "kind": "fill", "form": "one", "tone": "ink", "pts": [[-2.917, -1.667, 0], [-2.967, -1.479, 0], [-2.984, -1.292, 0], [-2.967, -1.104, 0], [-2.917, -0.917, 0], [-2.895, -1.287, 0], [-2.84, -1.624, 0], [-2.752, -1.926, 0], [-2.631, -2.195, 0], [-2.531, -2.355, 0], [-2.417, -2.5, 0], [-2.356, -2.394, 0], [-2.28, -2.303, 0], [-2.189, -2.227, 0], [-2.083, -2.167, 0], [-2.042, -2.435, 0], [-1.973, -2.65, 0], [-1.876, -2.81, 0], [-1.75, -2.917, 0], [-1.703, -2.759, 0], [-1.632, -2.616, 0], [-1.537, -2.488, 0], [-1.417, -2.375, 0], [-1.348, -2.617, 0], [-1.255, -2.802, 0], [-1.139, -2.93, 0], [-1.0, -3.0, 0], [-0.967, -2.79, 0], [-0.901, -2.595, 0], [-0.801, -2.415, 0], [-0.667, -2.25, 0], [-0.609, -2.544, 0], [-0.521, -2.781, 0], [-0.401, -2.961, 0], [-0.25, -3.083, 0], [-0.194, -2.878, 0], [-0.105, -2.692, 0], [0.015, -2.524, 0], [0.167, -2.375, 0], [0.224, -2.571, 0], [0.299, -2.712, 0], [0.391, -2.8, 0], [0.5, -2.833, 0], [0.541, -2.655, 0], [0.61, -2.491, 0], [0.708, -2.342, 0], [0.833, -2.208, 0], [0.893, -2.492, 0], [0.982, -2.719, 0], [1.101, -2.888, 0], [1.21, -2.977, 0], [1.25, -3.0, 0], [1.355, -2.753, 0], [1.472, -2.581, 0], [1.62, -2.431, 0], [1.75, -2.333, 0], [1.78, -2.556, 0], [1.831, -2.727, 0], [1.905, -2.847, 0], [2.0, -2.917, 0], [2.038, -2.728, 0], [2.107, -2.553, 0], [2.205, -2.394, 0], [2.333, -2.25, 0], [2.382, -2.389, 0], [2.44, -2.477, 0], [2.507, -2.514, 0], [2.583, -2.5, 0], [2.545, -2.108, 0], [2.573, -1.727, 0], [2.67, -1.358, 0], [2.833, -1.0, 0], [2.821, -1.38, 0], [2.848, -1.535, 0], [2.884, -1.623, 0], [2.917, -1.667, 0], [3.109, -1.705, 0], [3.271, -1.788, 0], [3.401, -1.914, 0], [3.5, -2.083, 0], [3.279, -2.229, 0], [3.094, -2.375, 0], [2.945, -2.521, 0], [2.833, -2.667, 0], [3.096, -2.749, 0], [3.208, -2.811, 0], [3.308, -2.887, 0], [3.396, -2.978, 0], [3.471, -3.082, 0], [3.583, -3.333, 0], [3.255, -3.32, 0], [2.938, -3.344, 0], [2.63, -3.404, 0], [2.333, -3.5, 0], [2.503, -3.57, 0], [2.654, -3.656, 0], [2.786, -3.758, 0], [2.9, -3.875, 0], [2.995, -4.008, 0], [3.071, -4.156, 0], [3.128, -4.32, 0], [3.167, -4.5, 0], [2.81, -4.31, 0], [2.427, -4.177, 0], [2.018, -4.102, 0], [1.583, -4.083, 0], [1.76, -4.217, 0], [1.909, -4.362, 0], [2.033, -4.521, 0], [2.129, -4.692, 0], [2.199, -4.875, 0], [2.243, -5.071, 0], [2.26, -5.279, 0], [2.25, -5.5, 0], [2.111, -5.314, 0], [1.956, -5.143, 0], [1.783, -4.986, 0], [1.594, -4.844, 0], [1.387, -4.715, 0], [1.164, -4.602, 0], [0.924, -4.502, 0], [0.667, -4.417, 0], [0.786, -4.593, 0], [0.877, -4.773, 0], [0.94, -4.956, 0], [0.975, -5.142, 0], [0.982, -5.331, 0], [0.96, -5.523, 0], [0.911, -5.718, 0], [0.833, -5.917, 0], [0.775, -5.717, 0], [0.695, -5.523, 0], [0.593, -5.337, 0], [0.469, -5.156, 0], [0.322, -4.982, 0], [0.154, -4.815, 0], [-0.037, -4.654, 0], [-0.25, -4.5, 0], [-0.225, -4.699, 0], [-0.225, -4.89, 0], [-0.25, -5.07, 0], [-0.3, -5.242, 0], [-0.375, -5.404, 0], [-0.475, -5.556, 0], [-0.6, -5.699, 0], [-0.75, -5.833, 0], [-0.72, -5.66, 0], [-0.714, -5.482, 0], [-0.73, -5.3, 0], [-0.771, -5.115, 0], [-0.835, -4.925, 0], [-0.922, -4.732, 0], [-1.167, -4.333, 0], [-1.216, -4.518, 0], [-1.283, -4.686, 0], [-1.37, -4.837, 0], [-1.475, -4.971, 0], [-1.599, -5.087, 0], [-1.742, -5.186, 0], [-1.903, -5.268, 0], [-2.083, -5.333, 0], [-2.0, -5.208, 0], [-1.938, -5.07, 0], [-1.896, -4.921, 0], [-1.875, -4.76, 0], [-1.875, -4.588, 0], [-1.896, -4.404, 0], [-2.0, -4.0, 0], [-2.097, -4.144, 0], [-2.205, -4.268, 0], [-2.324, -4.371, 0], [-2.454, -4.454, 0], [-2.595, -4.517, 0], [-2.747, -4.559, 0], [-2.91, -4.582, 0], [-3.083, -4.583, 0], [-2.967, -4.497, 0], [-2.87, -4.393, 0], [-2.79, -4.273, 0], [-2.729, -4.135, 0], [-2.686, -3.981, 0], [-2.661, -3.81, 0], [-2.667, -3.417, 0], [-2.877, -3.561, 0], [-3.1, -3.637, 0], [-3.335, -3.645, 0], [-3.583, -3.583, 0], [-3.456, -3.527, 0], [-3.344, -3.451, 0], [-3.247, -3.355, 0], [-3.167, -3.24, 0], [-3.102, -3.105, 0], [-3.052, -2.951, 0], [-3.0, -2.583, 0], [-3.174, -2.586, 0], [-3.329, -2.546, 0], [-3.466, -2.461, 0], [-3.583, -2.333, 0], [-3.464, -2.323, 0], [-3.354, -2.292, 0], [-3.255, -2.24, 0], [-3.167, -2.167, 0], [-3.089, -2.073, 0], [-3.021, -1.958, 0]]},
   {"part": "beside_hat", "kind": "fill", "form": "pair", "tone": "page", "pts": [[2.37, -0.6, 2], [4.4, -0.6, 2], [4.4, 3.4, 2], [2.37, 3.4, 2]]},
   {"part": "headphones", "kind": "line", "form": "one", "tone": "page", "w": 0.7, "pts": [[-3.458, -0.75, 0], [-3.446, -1.181, 0], [-3.393, -1.585, 0], [-3.305, -1.961, 0], [-3.182, -2.309, 0], [-3.027, -2.629, 0], [-2.844, -2.921, 0], [-2.634, -3.185, 0], [-2.401, -3.422, 0], [-2.147, -3.631, 0], [-1.874, -3.812, 0], [-1.586, -3.965, 0], [-1.285, -4.09, 0], [-0.973, -4.187, 0], [-0.653, -4.257, 0], [-0.328, -4.299, 0], [0.0, -4.312, 0], [0.328, -4.299, 0], [0.653, -4.257, 0], [0.973, -4.187, 0], [1.285, -4.09, 0], [1.586, -3.965, 0], [1.874, -3.812, 0], [2.147, -3.631, 0], [2.401, -3.422, 0], [2.634, -3.185, 0], [2.844, -2.921, 0], [3.027, -2.629, 0], [3.182, -2.309, 0], [3.305, -1.961, 0], [3.393, -1.585, 0], [3.446, -1.181, 0], [3.458, -0.75, 0]]},
   {"part": "headphones", "kind": "line", "form": "one", "tone": "ink", "w": 0.375, "pts": [[-3.458, -0.75, 0], [-3.446, -1.181, 0], [-3.393, -1.585, 0], [-3.305, -1.961, 0], [-3.182, -2.309, 0], [-3.027, -2.629, 0], [-2.844, -2.921, 0], [-2.634, -3.185, 0], [-2.401, -3.422, 0], [-2.147, -3.631, 0], [-1.874, -3.812, 0], [-1.586, -3.965, 0], [-1.285, -4.09, 0], [-0.973, -4.187, 0], [-0.653, -4.257, 0], [-0.328, -4.299, 0], [0.0, -4.312, 0], [0.328, -4.299, 0], [0.653, -4.257, 0], [0.973, -4.187, 0], [1.285, -4.09, 0], [1.586, -3.965, 0], [1.874, -3.812, 0], [2.147, -3.631, 0], [2.401, -3.422, 0], [2.634, -3.185, 0], [2.844, -2.921, 0], [3.027, -2.629, 0], [3.182, -2.309, 0], [3.305, -1.961, 0], [3.393, -1.585, 0], [3.446, -1.181, 0], [3.458, -0.75, 0]]},
   {"part": "under_hat", "kind": "fill", "form": "one", "tone": "page", "pts": [[-4.8, -4.8, 2], [4.8, -4.8, 2], [4.8, 0.771, 2], [2.958, 0.771, 2], [2.652, 0.647, 2], [2.292, 0.541, 2], [1.887, 0.455, 2], [1.446, 0.388, 2], [0.979, 0.341, 2], [0.494, 0.312, 2], [0.0, 0.302, 2], [-0.494, 0.312, 2], [-0.979, 0.341, 2], [-1.446, 0.388, 2], [-1.887, 0.455, 2], [-2.292, 0.541, 2], [-2.652, 0.647, 2], [-2.958, 0.771, 2], [-4.8, 0.771, 2]]},
   {"part": "ears", "kind": "line", "form": "pair", "tone": "ink", "w": 0.21, "pts": [[2.583, -0.5, 0], [2.717, -0.713, 0], [2.884, -0.855, 0], [3.071, -0.926, 0], [3.262, -0.929, 0], [3.442, -0.867, 0], [3.596, -0.741, 0], [3.708, -0.553, 0], [3.765, -0.305, 0], [3.75, 0.0, 0], [3.689, 0.253, 0], [3.599, 0.444, 0], [3.49, 0.594, 0], [3.373, 0.722, 0], [3.262, 0.851, 0], [3.167, 1.0, 0], [3.066, 1.126, 0], [2.941, 1.176, 0], [2.812, 1.156, 0], [2.698, 1.074, 0], [2.615, 0.936, 0], [2.583, 0.75, 0]]},
   {"part": "headphones", "kind": "fill", "form": "pair", "tone": "page", "pts": [[4.667, 0.917, 0], [4.638, 1.132, 0], [4.555, 1.333, 0], [4.423, 1.506, 0], [4.25, 1.638, 0], [4.049, 1.722, 0], [3.833, 1.75, 0], [3.333, 1.75, 0], [3.118, 1.722, 0], [2.917, 1.638, 0], [2.744, 1.506, 0], [2.612, 1.333, 0], [2.528, 1.132, 0], [2.5, 0.917, 0], [2.5, -0.833, 0], [2.528, -1.049, 0], [2.612, -1.25, 0], [2.744, -1.423, 0], [2.917, -1.555, 0], [3.118, -1.638, 0], [3.333, -1.667, 0], [3.833, -1.667, 0], [4.049, -1.638, 0], [4.25, -1.555, 0], [4.423, -1.423, 0], [4.555, -1.25, 0], [4.638, -1.049, 0], [4.667, -0.833, 0]]},
   {"part": "headphones", "kind": "fill", "form": "pair", "tone": "ink", "pts": [[4.542, 0.958, 0], [4.519, 1.131, 0], [4.452, 1.292, 0], [4.346, 1.43, 0], [4.208, 1.536, 0], [4.048, 1.602, 0], [3.875, 1.625, 0], [3.792, 1.625, 0], [3.619, 1.602, 0], [3.458, 1.536, 0], [3.32, 1.43, 0], [3.214, 1.292, 0], [3.148, 1.131, 0], [3.125, 0.958, 0], [3.125, -0.875, 0], [3.148, -1.048, 0], [3.214, -1.208, 0], [3.32, -1.346, 0], [3.458, -1.452, 0], [3.619, -1.519, 0], [3.792, -1.542, 0], [3.875, -1.542, 0], [4.048, -1.519, 0], [4.208, -1.452, 0], [4.346, -1.346, 0], [4.452, -1.208, 0], [4.519, -1.048, 0], [4.542, -0.875, 0]]},
   {"part": "headphones", "kind": "fill", "form": "pair", "tone": "ink", "pts": [[2.958, 1.146, 0], [2.944, 1.218, 0], [2.903, 1.278, 0], [2.843, 1.319, 0], [2.771, 1.333, 0], [2.771, 1.333, 0], [2.699, 1.319, 0], [2.638, 1.278, 0], [2.598, 1.218, 0], [2.583, 1.146, 0], [2.583, -1.062, 0], [2.598, -1.134, 0], [2.638, -1.195, 0], [2.699, -1.236, 0], [2.771, -1.25, 0], [2.771, -1.25, 0], [2.843, -1.236, 0], [2.903, -1.195, 0], [2.944, -1.134, 0], [2.958, -1.062, 0]]},
   {"part": "hat", "kind": "fill", "form": "one", "tone": "ink", "pts": [[-2.625, -0.25, 2], [-2.632, -0.564, 2], [-2.589, -0.854, 2], [-2.5, -1.118, 2], [-2.369, -1.357, 2], [-2.201, -1.57, 2], [-1.999, -1.759, 2], [-1.768, -1.922, 2], [-1.511, -2.061, 2], [-1.234, -2.174, 2], [-0.94, -2.262, 2], [-0.634, -2.325, 2], [-0.319, -2.362, 2], [0.0, -2.375, 2], [0.319, -2.362, 2], [0.634, -2.325, 2], [0.94, -2.262, 2], [1.234, -2.174, 2], [1.511, -2.061, 2], [1.768, -1.922, 2], [1.999, -1.759, 2], [2.201, -1.57, 2], [2.369, -1.357, 2], [2.5, -1.118, 2], [2.589, -0.854, 2], [2.632, -0.564, 2], [2.625, -0.25, 2]]},
   {"part": "hat", "kind": "line", "form": "one", "tone": "ink", "w": 0.25, "pts": [[-2.625, -0.25, 2], [-2.632, -0.564, 2], [-2.589, -0.854, 2], [-2.5, -1.118, 2], [-2.369, -1.357, 2], [-2.201, -1.57, 2], [-1.999, -1.759, 2], [-1.768, -1.922, 2], [-1.511, -2.061, 2], [-1.234, -2.174, 2], [-0.94, -2.262, 2], [-0.634, -2.325, 2], [-0.319, -2.362, 2], [0.0, -2.375, 2], [0.319, -2.362, 2], [0.634, -2.325, 2], [0.94, -2.262, 2], [1.234, -2.174, 2], [1.511, -2.061, 2], [1.768, -1.922, 2], [1.999, -1.759, 2], [2.201, -1.57, 2], [2.369, -1.357, 2], [2.5, -1.118, 2], [2.589, -0.854, 2], [2.632, -0.564, 2], [2.625, -0.25, 2]]},
   {"part": "hat", "kind": "fill", "form": "one", "tone": "ink", "pts": [[0.208, -2.458, 2], [0.188, -2.368, 2], [0.13, -2.295, 2], [0.046, -2.255, 2], [-0.046, -2.255, 2], [-0.13, -2.295, 2], [-0.188, -2.368, 2], [-0.208, -2.458, 2], [-0.188, -2.549, 2], [-0.13, -2.621, 2], [-0.046, -2.661, 2], [0.046, -2.661, 2], [0.13, -2.621, 2], [0.188, -2.549, 2]]},
   {"part": "hat", "kind": "fill", "form": "one", "tone": "page", "pts": [[0.0, -1.262, 2], [0.095, -1.271, 2], [0.185, -1.299, 2], [0.269, -1.343, 2], [0.342, -1.403, 2], [0.402, -1.476, 2], [0.446, -1.56, 2], [0.474, -1.651, 2], [0.483, -1.745, 2], [0.474, -1.84, 2], [0.446, -1.93, 2], [0.402, -2.014, 2], [0.342, -2.087, 2], [0.269, -2.147, 2], [0.185, -2.191, 2], [0.095, -2.219, 2], [0.0, -2.228, 2], [-0.095, -2.219, 2], [-0.185, -2.191, 2], [-0.269, -2.147, 2], [-0.342, -2.087, 2], [-0.402, -2.014, 2], [-0.446, -1.93, 2], [-0.474, -1.84, 2], [-0.483, -1.745, 2], [-0.474, -1.651, 2], [-0.446, -1.56, 2], [-0.402, -1.476, 2], [-0.342, -1.403, 2], [-0.269, -1.343, 2], [-0.185, -1.299, 2], [-0.095, -1.271, 2]]},
   {"part": "hat", "kind": "fill", "form": "one", "tone": "ink", "pts": [[0.0, -1.31, 2], [0.085, -1.319, 2], [0.167, -1.344, 2], [0.241, -1.384, 2], [0.307, -1.438, 2], [0.361, -1.504, 2], [0.401, -1.578, 2], [0.426, -1.66, 2], [0.435, -1.745, 2], [0.426, -1.83, 2], [0.401, -1.912, 2], [0.361, -1.986, 2], [0.307, -2.052, 2], [0.241, -2.106, 2], [0.167, -2.146, 2], [0.085, -2.171, 2], [0.0, -2.18, 2], [-0.085, -2.171, 2], [-0.167, -2.146, 2], [-0.241, -2.106, 2], [-0.307, -2.052, 2], [-0.361, -1.986, 2], [-0.401, -1.912, 2], [-0.426, -1.83, 2], [-0.435, -1.745, 2], [-0.426, -1.66, 2], [-0.401, -1.578, 2], [-0.361, -1.504, 2], [-0.307, -1.438, 2], [-0.241, -1.384, 2], [-0.167, -1.344, 2], [-0.085, -1.319, 2]]},
   {"part": "hat", "kind": "fill", "form": "one", "tone": "page", "pts": [[0.0, -1.364, 2], [0.075, -1.371, 2], [0.146, -1.393, 2], [0.211, -1.428, 2], [0.269, -1.476, 2], [0.317, -1.534, 2], [0.352, -1.599, 2], [0.373, -1.67, 2], [0.381, -1.745, 2], [0.373, -1.82, 2], [0.352, -1.891, 2], [0.317, -1.957, 2], [0.269, -2.014, 2], [0.211, -2.062, 2], [0.146, -2.097, 2], [0.075, -2.118, 2], [0.0, -2.126, 2], [-0.075, -2.118, 2], [-0.146, -2.097, 2], [-0.211, -2.062, 2], [-0.269, -2.014, 2], [-0.317, -1.957, 2], [-0.352, -1.891, 2], [-0.373, -1.82, 2], [-0.381, -1.745, 2], [-0.373, -1.67, 2], [-0.352, -1.599, 2], [-0.317, -1.534, 2], [-0.269, -1.476, 2], [-0.211, -1.428, 2], [-0.146, -1.393, 2], [-0.075, -1.371, 2]]},
   {"part": "hat", "kind": "fill", "form": "one", "tone": "ink", "pts": [[-0.272, -1.479, 2], [-0.225, -1.516, 2], [-0.174, -1.545, 2], [-0.118, -1.567, 2], [-0.059, -1.58, 2], [0.0, -1.585, 2], [0.059, -1.58, 2], [0.118, -1.567, 2], [0.174, -1.545, 2], [0.225, -1.516, 2], [0.272, -1.479, 2], [0.24, -1.449, 2], [0.205, -1.424, 2], [0.167, -1.403, 2], [0.127, -1.386, 2], [0.086, -1.374, 2], [0.043, -1.366, 2], [0.0, -1.364, 2], [-0.043, -1.366, 2], [-0.086, -1.374, 2], [-0.127, -1.386, 2], [-0.167, -1.403, 2], [-0.205, -1.424, 2], [-0.24, -1.449, 2]]},
   {"part": "hat", "kind": "line", "form": "one", "tone": "page", "w": 0.46, "pts": [[-2.958, 0.375, 2], [-2.859, 0.158, 2], [-2.711, -0.038, 2], [-2.519, -0.214, 2], [-2.289, -0.369, 2], [-2.025, -0.503, 2], [-1.732, -0.617, 2], [-1.414, -0.71, 2], [-1.078, -0.782, 2], [-0.727, -0.834, 2], [-0.366, -0.865, 2], [0.0, -0.875, 2], [0.366, -0.865, 2], [0.727, -0.834, 2], [1.078, -0.782, 2], [1.414, -0.71, 2], [1.732, -0.617, 2], [2.025, -0.503, 2], [2.289, -0.369, 2], [2.519, -0.214, 2], [2.711, -0.038, 2], [2.859, 0.158, 2], [2.958, 0.375, 2], [2.652, 0.251, 2], [2.292, 0.145, 2], [1.887, 0.059, 2], [1.446, -0.008, 2], [0.979, -0.055, 2], [0.494, -0.084, 2], [0.0, -0.094, 2], [-0.494, -0.084, 2], [-0.979, -0.055, 2], [-1.446, -0.008, 2], [-1.887, 0.059, 2], [-2.292, 0.145, 2], [-2.652, 0.251, 2], [-2.958, 0.375, 2]]},
   {"part": "hat", "kind": "fill", "form": "one", "tone": "page", "pts": [[-2.958, 0.375, 2], [-2.859, 0.158, 2], [-2.711, -0.038, 2], [-2.519, -0.214, 2], [-2.289, -0.369, 2], [-2.025, -0.503, 2], [-1.732, -0.617, 2], [-1.414, -0.71, 2], [-1.078, -0.782, 2], [-0.727, -0.834, 2], [-0.366, -0.865, 2], [0.0, -0.875, 2], [0.366, -0.865, 2], [0.727, -0.834, 2], [1.078, -0.782, 2], [1.414, -0.71, 2], [1.732, -0.617, 2], [2.025, -0.503, 2], [2.289, -0.369, 2], [2.519, -0.214, 2], [2.711, -0.038, 2], [2.859, 0.158, 2], [2.958, 0.375, 2], [2.652, 0.251, 2], [2.292, 0.145, 2], [1.887, 0.059, 2], [1.446, -0.008, 2], [0.979, -0.055, 2], [0.494, -0.084, 2], [0.0, -0.094, 2], [-0.494, -0.084, 2], [-0.979, -0.055, 2], [-1.446, -0.008, 2], [-1.887, 0.059, 2], [-2.292, 0.145, 2], [-2.652, 0.251, 2]]},
   {"part": "hat", "kind": "fill", "form": "one", "tone": "half", "pts": [[-2.927, 0.452, 2], [-2.624, 0.329, 2], [-2.271, 0.226, 2], [-1.872, 0.141, 2], [-1.436, 0.075, 2], [-0.972, 0.028, 2], [-0.491, -0.001, 2], [0.0, -0.01, 2], [0.491, -0.001, 2], [0.972, 0.028, 2], [1.436, 0.075, 2], [1.872, 0.141, 2], [2.271, 0.226, 2], [2.624, 0.329, 2], [2.948, 0.458, 2], [2.97, 0.457, 2], [3.01, 0.44, 2], [3.036, 0.405, 2], [3.041, 0.383, 2], [3.034, 0.34, 2], [2.934, 0.123, 2], [2.767, -0.1, 2], [2.566, -0.283, 2], [2.327, -0.443, 2], [2.055, -0.581, 2], [1.755, -0.697, 2], [1.432, -0.791, 2], [1.095, -0.863, 2], [0.734, -0.917, 2], [0.368, -0.948, 2], [-0.002, -0.958, 2], [-0.368, -0.948, 2], [-0.734, -0.917, 2], [-1.095, -0.863, 2], [-1.432, -0.791, 2], [-1.755, -0.697, 2], [-2.063, -0.577, 2], [-2.327, -0.443, 2], [-2.566, -0.283, 2], [-2.777, -0.088, 2], [-2.934, 0.123, 2], [-3.041, 0.361, 2], [-3.036, 0.405, 2], [-3.01, 0.44, 2], [-2.97, 0.457, 2]]}
  ],
  "note": "What he can wear, as in his show (just a small bow tie). Our own flat drawing, each part on its own or with others, off to start with; his ears and the headphones go by themselves, and the headphones lie over the ears. Since 1.1.450, as asked on 2026-12-26: the windblown hair, a baseball cap to the front whose badge is the tiny Home of mode_icon, in the cap's own two colors, big round headphones under it, and his ears; puck-firmware/tools/looks.py makes their layers from that drawing. In radii of an eye, down being more, but px: one unit of the bow tie on the 360 circle when an eye is 15. A point's third number says from where: 0 the middle of his eyes, 1 (or none) his neck in units of the tie, 2 where the hat's brim rests. form: whole is half a shape with its mirror, pair a part on each side, one as it is. kind: fill or line (w wide); edge: a line round a fill. Tone half is the ink at half strength over the page, for the cap's visor, so it is the mix of whatever two colors the screen has. Tone page gives the page back: the dark gap round the headphones over his hair; and under the cap his hair and the headphones' band are hidden above the peak (part under_hat) and his hair beside it (beside_hat), so only the fringe shows. band and hair: how high over his eyes the headphones and the hair go. hat: how high over his eyes the brim rests with hair, with eyebrows, with lashes, with none of them; high: its own height; grip: how far out a hand holds the brim; lift: how high he lifts it in the show. tie_free: the least room between his mouth and the bow tie, which goes down when he opens it wide. neck: how far under his eyes it is with a mouth, a mouth and a nose, a nose, neither. out: how far a part goes to the side. room: px of the 360 circle for all of him on the Face page"
 },
 "home_bar": {
  "r": 0.93,
  "half": 0.25,
  "line": 0.036,
  "ink": 0.75,
  "solid": { "drop": 0.012, "wide": 1.35, "dark": 0.3, "at": 0.24, "line": 0.42, "high": 0.32, "low": 0.3 },
  "touch": { "half": 0.6, "top": 0.845 },
  "drop_from": 1.02,
  "rests": { "show_s": 3, "leave_ms": 620, "back_ms": 120, "seen": 0.8, "lift": 8, "follows": 0.35 }, "sinks": 0.13, "rise_ms": 420, "own": [0.05, 0.05],
  "note": "rests: one way for the two bars, the one at the bottom and the one at the top of the first screen, which is the same upside down. It shows for show_s after the page came up, then in leave_ms it slides out past the rim (sinks), as long and as thick as ever. Any touch brings the one at the top back in rise_ms; the one at the bottom comes back with the next page, or stays (shared/settings.js bar_fades), and what it stands for works all the same. back_ms: how fast it is lit, and how fast it is back under a finger that goes up from down there, which it follows by that part of its way (follows), up to lift, px of 360. seen: how much of it shows where it is see-through (bar_look): the circles then lie behind it, at the foot of the glass. The way back, at the bottom of every page but the first screen and the ones that need the whole glass: a thin curved bar on the same middle as the glass, in the page's own ink. It lies on the page, so it comes and goes with it, and says that there is something to go up to; a swipe up from there, or from anywhere low, goes back, and a tap does nothing. r: how far it lies from the middle, half: half of its length in radians, line: how thick, ink: how much of it shows. Where it is solid it is a floor: circles land on it and rest there, and none lies over it, and they may roll off its ends; gone, it lets them down. It is a thing that lies on the page, never one that appears: solid: its shadow, so far under it, so much wider and so dark, and on the bar, at to each side of its middle, a line lighter by high over it and one darker by low under it, each line of its thickness; Flat look has none of that. sinks: so much further from the middle its floor goes with it, down to the foot of the glass. own: where it lies is always its own place for a finger, so much further in and round, also while a circle lies there: a swipe up is Back, and a tap is the circle's. Where there is none, on the first screen, they fall to the foot of the glass (js/circle-map.js floor, main/circles.c circles_floor). touch: where a finger takes hold of it, so far to each side and down from top; a touch that begins on a circle is always the circle's. While a coin is held that can be let go over the bottom (js/circle-wallet.js hole), the bottom arc comes up from drop_from in its place. In radii of the screen"
 },
 "home_top": {
  "hang": { "wait_s": 12, "after_s": 0.5, "every_s": 4.5, "edge": 44, "in_ms": 450, "stay_ms": 1100, "sway": 9, "pace": 5.2, "calms": 0.5, "look": [0.025, -0.9], "bar": { "up": 12, "half": 26, "line": 5, "ink": 0.45 } },
  "arrow": { "y": [-138, -112], "shaft": [-20, 6], "head": [11, -5, 7], "line": 6, "s": 1.3 },
  "note": "The top of the first screen, web and Jonemo, in px of the 360 glass from its middle, down being more: from there comes the sheet with Settings (sheet, quick), and it is out of sight there. The home bar, turned over, lies there along the glass and says that something can be pulled. It rests as every home bar (home_bar). hang: after the opening the sheet comes down by itself in in_ms, its edge so far under the top, hangs there for stay_ms, swaying by sway px at pace radians a second, less and less by calms, and goes up again as one that is let go; his eyes follow it: look, so far sideways for each px that it sways, and up; bar, on Jonemo: a short bar along its edge, up over it and half to each side. A touch ends it at once. It comes only while he says to swipe down, with the arrow: after_s into it, and again every_s later while he still says it. arrow: while he says to swipe down (shared/guide.js pull): its point goes from y to y in the first part of s seconds, then it fades; shaft: from and to over that point, head: half its width, where its ends are and its tip, line: how thick"
 },
 "sign_icons": {
  "speak": "M9 6.500a3 3 0 0 1 6 0v5a3 3 0 0 1-6 0zM5.500 11.500a6.500 6.500 0 0 0 13 0M12 18v3",
  "again": "M19.500 12a7.500 7.500 0 1 1-2.400-5.500M19.500 3.500v4h-4", "play": "M8 5.500v13l10.500-6.500z", "stop": "M8.500 6.500h7a2 2 0 0 1 2 2v7a2 2 0 0 1-2 2h-7a2 2 0 0 1-2-2v-7a2 2 0 0 1 2-2z", "pause": "M9 6v12M15 6v12",
  "save": "M12 3.500V15M8.200 11.200L12 15l3.800-3.800M5 19.500h14", "add": "M12 5.500v13M5.500 12h13", "take": "M5.500 12h13", "remove": "M7 7l10 10M17 7L7 17", "check": "M5 12.500l4.500 4.500L19 7.500", "erase": "M9 6.500h9a2 2 0 0 1 2 2v7a2 2 0 0 1-2 2H9L3.500 12zM11.500 9.700l4.600 4.600M16.100 9.700l-4.600 4.600",
  "copy": "M11 8.500h6a2.500 2.500 0 0 1 2.500 2.500v6a2.500 2.500 0 0 1-2.500 2.500h-6a2.500 2.500 0 0 1-2.500-2.500v-6a2.500 2.500 0 0 1 2.500-2.500zM15.500 8.500V6.500a2 2 0 0 0-2-2h-7a2 2 0 0 0-2 2v7a2 2 0 0 0 2 2h2",
  "shift": "M12 4l8 8h-4.500v7h-7v-7H4z", "up": "M12 3a9 9 0 1 1 0 18a9 9 0 0 1 0-18zM12 16.200V8M8.400 11.500L12 7.900l3.600 3.600",
  "look": "M2.500 12a12 12 0 0 1 19 0a12 12 0 0 1-19 0zM12 9.200a2.800 2.800 0 1 1 0 5.600a2.800 2.800 0 0 1 0-5.600z", "hide": "M2.500 12a12 12 0 0 1 19 0a12 12 0 0 1-19 0zM12 9.200a2.800 2.800 0 1 1 0 5.600a2.800 2.800 0 0 1 0-5.600zM5 19.500L19 4.500",
  "write": "M4.500 19.500l1-4L16 5a2.100 2.100 0 0 1 3 3L8.500 18.500zM14 7l3 3", "web": "M12 4a8 8 0 1 1 0 16a8 8 0 0 1 0-16zM4 12h16M12 4a5 8 0 0 1 0 16a5 8 0 0 1 0-16z",
  "lock": "M7 11h10a1.800 1.800 0 0 1 1.800 1.800v5.400a1.800 1.800 0 0 1 -1.800 1.800h-10a1.800 1.800 0 0 1 -1.800 -1.800v-5.400a1.800 1.800 0 0 1 1.800 -1.800zM8.200 11v-3a3.800 3.800 0 0 1 7.600 0v3", "bulb": "M9.400 17.700v-2.350a4.900 4.900 0 1 1 5.200 0V17.700zM10 20.700h4", "bulb_low": "M9.400 17.700v-2.350a4.900 4.900 0 1 1 5.200 0V17.700zM10 20.700h4M12 4.300V2.300M7.100 6.300L5.700 4.900M16.900 6.300L18.300 4.900", "bulb_lit": "M9.400 17.700v-2.350a4.900 4.900 0 1 1 5.200 0V17.700zM10 20.700h4M5.100 11.200H3.100M18.900 11.200H20.900M12 4.300V2.300M7.100 6.300L5.700 4.900M16.900 6.300L18.300 4.900", "send": "M12 15V4M7.500 8.500L12 4l4.500 4.500M4.500 15.500v2.500a2 2 0 0 0 2 2h11a2 2 0 0 0 2-2v-2.500",
  "note": "The pictures of the signs, lines on a square of 24, as an SVG path; the web app draws them as they are, tools/sign_icons.mjs makes them lines for the devices"
 },
 "typing": {
  "list_beside": 46, "list_soft": [0.35, 0.62], "had": { "x": [-48, -34], "ink": [0.5, 0.28], "strip": 24 },
  "w": [30.22, 36, 37], "row_x": [0, 0, 21], "h": 46, "gap": [3.2, 4.6], "px": 24, "lit_px": 28, "row_y": -46, "side_x": 110, "side_px": 24, "side_w": 24, "mark_px": 14,
  "foot_y": 89, "foot": [68, 94], "space": [164, 32, 16], "space_px": 16, "go": [56, 66, 28, 14, -42, 96], "more": [-128, 46, 32, 28, 0], "more_near": 20, "more_px": 28, "more_size": [12, 18.5, 1.9, 0.8], "look": [-113, -86, 40, 32], "hear": { "title_y": -118, "px": 22, "y": -84, "step": 26, "rows": 5, "w": 236, "unsure": 0.5, "wave": { "w": 0.9, "y": 0.385, "h": 0.13 } }, "pad": { "y": -122, "up": 86, "r": 232, "from": 6, "letter": 9, "row": 21, "fast": [120, 700, 1.9], "ms": 220, "hold_ms": 450, "signs": [52, 44, 82], "sign": [6, 2.2, 0.75], "rest": [22, 11, 28, 4.5, 0.4] }, "clear": [113, -84, 18, 18], "clear_near": 22, "clear_x": [6, 1.6], "arrow": [66, 4, 2],
  "title_px": 18, "title_w": 160, "text_px": 22, "text_w": 186, "rows_y": [-124, -101, -79], "one_y": [-118, -84], "dot": [3.4, 10.5], "rows_px": 18, "rows_w": 186, "caret": [2, 24, 3], "picked": [3, 0, 5], "blink_ms": 530, "roll": { "from": 7, "bar": [3, 0.4, 6], "slows": 3.2, "rests": 60 }, "hint": 0.55, "hint_px": 18, "tip_px": 14,
  "chip": { "h": 32, "px": 16, "pad": 10, "gap": 5, "w": 196, "to": 88, "pale": 0.2 }, "off_ink": 0.07,
  "slide": [8, 7.5], "touch": 92, "tip": [3, 4000], "wrong": [9, 480, 3], "read_ms": 1500,
  "aim": { "sure": 8, "lean": 1.4 }, "grow": { "words": 1.85, "off": 0.84, "ink": 0.42, "most": 21, "air": 5, "beside": 2, "ms": 220 },
  "pop": { "w": 50, "h": 54, "up": 78, "top": 104, "round": 13, "rim": 172, "in": 19, "stem": 28, "neck": [13, 8], "foot": 18, "foot_round": 8, "shadow": [0.55, 8, 4], "px": 40, "ms": 200, "fade_ms": 100 },
  "near": 26, "held": 0.45, "again_ms": [450, 90], "twice_ms": 350,
  "layers": {
   "letters": ["qwertyuiop", "asdfghjkl", "zxcvbnm"],
   "numbers": ["1234567890", "-/:;()$&@", "\".,?!'+"],
   "signs": ["[]{}#%^*+=", "_\\|~<>`/-", "\".,?!'@"]
  },
  "marks": { "letters": "abc", "numbers": "123", "signs": "#+=" },
  "note": "The one keyboard for the round glass, on Jonemo wherever something is typed (main/keyboard.c); the web app has the phone's. Lengths are px of the 360 glass from its middle, down being more. Only letters, with nothing round them; the space bar is its word between two arrows. All of them stay clear of the glass's shaded edge, and the middle row stands on the middle of the glass. picked: a word that was tapped on the page that shows the text, with its two colors the other way round: how far that goes beside it, how much higher than its row, how round. w, one for each row, and h: from one key to the next, row_x: how far right of the middle the row stands, gap: what is no key of that; side: shift and erase, mirrored at the two ends of the space bar's row; foot: from where on down a touch is that row's, and from where out it is one of those two; more: the way to the numbers and back, left of z: its middle, its size and its corners, more_near: how far round its middle it is touched; more_px: the letters its word is made from, more_size: how wide and how tall they get, in px of a font, so that it is as tall as the row's small letters, how much further apart, how much bolder; hear: while someone speaks in place of typing, the keys are away and what is heard stands in up to so many rows, the last ones, of px, w wide, the first at y and each step under the one before, with unsure of its ink for the last words, which may still change; title_y: Listening, wave: the wave under them, in radii of the glass; look and clear: the two places beside the text, left and right, on every page that is typed on. Left the eye beside a password, which is dots until it is tapped; a crossed-out eye: it is hidden. Right the microphone that begins it. The X in a thin circle takes all of the text away, there while something is typed: on the right in place of the microphone where the text is hidden, or where there is none, else on the left, clear_x: how wide the X is and how thick the lines, clear_near: how far round it it is touched. A layer is three rows, always as long as these; in numbers and signs shift leads from one to the other, and a space goes back to the letters. The letter under the finger is lit_px high and stands over the finger as well, on a tile that narrows to a stem down to its key (pop: the tile w by h, how far up, how high at most, its corners, how near the rim; the stem and where the neck between them begins and ends, foot: how far below the key it ends; shadow: how dark, how soft, how far down), until ms after the finger has gone, fading in the last fade_ms of them; a new touch takes it away at once. In a password the last letter can be read for read_ms, or until the next one is typed; then it is a dot. A letter counts when the finger is lifted; until then it slides to the next one, and a finger between two takes the nearer one, up to near from it. held: how much of a key shows while it is pressed; again_ms: erase that is held goes on after the first and then every so many; twice_ms: two taps on shift keep it on. What is typed stands at one_y, the title and one line of text_px, while it is no wider than text_w (dot: a hidden letter, how big and how wide); else at rows_y, two rows under the title; after that rows of rows_px, rows_w wide, that turn as scroll_text says. slide: on the space bar a finger that has gone the first of it sideways moves the place where the next letter goes, one letter for every second of it (arrow: the points at its two ends that say so, until it was done once: how far from its middle, how big, how thick); tip: from so many letters on a line says it too, in the title's place, for so many ms, and so does one that no more letters fit; a tap or a finger on the text, up to touch from the middle, puts it there. chip: where only words of a list can be typed, the ones that still fit stand in place of the space bar, three at most, w wide in all; pale: how much of the ink is behind the one that says how many fit; off_ink: a letter that leads to no word. What goes on is the circle from the bottom edge (low_circle), faded until enough is typed. aim: a likelier key is easier to hit: where one key's place ends and the next one's begins moves by lean px for each half as likely (shared/letters.js, or the words that still fit), but never nearer than sure to a key's middle, and a letter that leads to no word gives its place away. grow: with keys_move on, where the words of a seed phrase are typed, the letters that can come next get larger once they are at most most, each from its own middle, up to words times, as far as air stays between two of them and beside between one and a paler one; those that lead to no word are off times as large and have ink of their ink, in place of off_ink. Size and ink change in one motion of ms, and no letter leaves its place. In a text of one's own no letter changes. Never where a password is typed. pad: the area at the foot, where it is a pad for the finger. It comes up over the keys by up, to a circle of r, in ms, once the space bar was held for hold_ms and until it is let go: from: so far a finger goes before it moves something, a letter and a row for so many, up to fast[2] times as far between the speeds fast[0] and fast[1]; signs: the ways it can go, how far they stand from their middle, sideways and up and down, and that from its top; rest: the same while it is small. roll: a text with more rows than there is room for goes up and down under the finger, typed or spoken; from: how far it goes before that begins, sideways it is the caret's; bar: the line beside it that shows where in the text this is, how wide, how dark and how far from the words; slows, a second: how fast it slows down once let go; rests: ms to come to rest on a whole row"
 },
 "pin": {
  "least": 0.185, "most": 0.205, "most_ok": 0.205, "level": -0.39, "act_at": [0.19, 0.775], "act_r": 0.175, "act_px": 38, "ok_look": ["#A3BE8C", "#283917"], "erase_look": ["#411A23", "#EAC8CF"], "in": 0.5, "head_x": 0.62, "head_y": -0.39, "eyes_x": 0.16, "eyes_y": -0.215, "fast": 1.6, "deals": 24, "held": 0.86, "free": 0.16,
  "title_y": -0.725, "ask_title_y": -0.79, "ask_low_y": -0.675, "title_px": 24, "two_y": -0.745, "two_px": 20, "wait_sub_y": 99, "wait_says_y": 268, "wait_wheel": { "y": 0.09, "high": 0.94, "step_deg": 21, "wide": 1.25 }, "dots_y": -0.575, "dot_px": 14, "dot_gap_px": 23, "dots_px": 289, "shows_s": 1, "shown_px": 20, "low_y": -0.475, "low_px": 18, "does_y": 0, "does_px": 20,
  "grid": { "x": 0.36, "y": -0.283, "step": 0.34, "r": 0.155 },
  "ring": { "w": 0.039, "in": 0.03 }, "idle_s": 300, "making_s": 1800, "asks": 3, "now_y": -0.06, "now_r": 0.2, "now_sign": 1.7, "now_clear": 0.17, "shuts_s": 0.34, "shut_s": 0.35, "words": 3, "word_r": 0.31, "skip_r": 0.22,
  "note": "The PIN's pages, only on Jonemo. shows_s: for so long the digit typed last stands in its place as itself, in letters of shown_px, before it is a dot like the others; the next one typed makes it a dot at once. wait_wheel: Require PIN's times, a wheel so high (carousel high), all five in view. now: the lock in Settings that locks at once: y its middle, r the finger's room, sign how big, clear how far the circles stay from it. least and most: how big a number's circle is, in radii of the glass; most_ok: where an OK falls with them; act_r: OK and the one that takes a digit back, act_px high its sign. Those two never fall: OK stands left and the other right of the middle at act_at, and the numbers fall onto them. ok_look, erase_look: their colors and that of the sign on them; they are gray while there is nothing for them to do (erase.button off, as Reset). level: no number's top may stand higher than that, so the pile is wide and flat. in: how far from the top they come in, to either side, in radians. head: half the width and the lower end of the title, the dots and Forgot?, which no circle may lie on; eyes: the same of his eyes under them. fast: how much faster than on the other pages they fall, so that all lie still in under two seconds. dot, dot_gap, dots: how big a dot is, how far to the next, and how long their one line may get; more digits than that has room for stand closer and are smaller, 32 in a new PIN at most. deals: after so many bad piles in a row the grid is shown. While the PIN is worked through the numbers are gone, and what is being done stands at does_y, does_px high. held: how big a circle is under the finger; its color doesn't change then, since that would show the number to others. free: each number has a shade of its own between the page's two colors, 1 to 9 and 0 from dark to light, and this much is left at the end that is the page's own. title, dots, low (Forgot?): where they stand. grid: the numbers in rows, x and step between them, y the first row; there OK stands left of the 0 and the other right of it. ring: the work's progress, along the edge. idle_s: where the screen never goes dark, the PIN is asked for so long after the last touch; making_s: and while another wallet is being made or typed. notice_s: so long before the PIN is asked for again the screen says so, where it is lit. asks, words: how many words of the copy are asked for, and among how many"
 },
 "about": {
  "top": -0.585, "low": 0.64, "clear": 0.22, "title_px": 24, "title_gap": 32, "fact_px": 18, "fact_gap": 24, "row_px": 17, "row_gap": 14, "link_gap": 30, "line": 1.2, "under": 9, "touch": 22, "soft": 0.8,
  "note": "Settings > General > About. top: the middle of its name; low: how far down its text goes; clear: the web app's circles lie under this; title_gap, fact_gap, row_gap: from one line to the next, and to the two lines that can be tapped, link_gap apart: What is Jonemo?, which plays the guide, and Why is Jonemo safe?, which opens a page to read; line, under: the line under it, in the web app, and how far under its middle; touch: half the height that a finger has; soft: how much of the ink the facts have. top, low and clear in parts of the circle's radius, the rest in the 360 unit"
 },
 "bright": { "word_px": 16, "rows_y": -0.365, "step": 0.224, "px": 30, "wheel_x": 0.1, "words_x": -0.2, "unit_x": 0.26, "says_y": 0.485, "bulb_r": 0.2, "bulb_y": 0.7, "sign": 1.5, "roll_ms": 450,
  "note": "Settings > Display > Brightness, on Jonemo, in radii from the middle of the glass: its name, then how bright it is and the three times, a word, its number and the unit to a row, and at the foot the bulb with its words over it. The web app, whose light is the phone's, has only the times that it has a use for, as carousel rows.big says"
 },
 "clock_page": {
  "wheel_px": 28, "wheel_wide": 0.34, "time_px": 40, "switch": 0.24, "rows": [-0.355, 0.39, 0.085, -0.2], "words_px": 18, "half_px": 22, "pair_step": 0.34, "side": 0.95, "zone_gap": 0.045, "half_x": 0.2, "half_gap": 0.035, "digit": 0.69, "pair_x": [-0.37, 0.37], "pair_out": 0.09, "date_x": [-0.45, -0.02, 0.45], "date_y": 0.0, "date_wide": [0.3, 0.36, 0.46],
  "note": "Date & Time, only on Jonemo (shared/menu.js clock), in Settings and at the first setup alike. rows: the middle of each of its four parts, all of them above the next step's circle (low.button_top), in this order though from the top they are Set Automatically, the date, the time and the two switches: Set Automatically, its words and its switch on one row, switch wide, the two together in the middle; the switches 24-hour and Summer time, their words under them and their middles at pair_x, as far left as right of the middle; the time and the zone; the date. The time's row is three wheels that turn up and down, wheel_wide across and their writing wheel_px high: the hour, the minute, pair_step from the one to the other, a colon between the two and AM or PM after them, and how far from GMT, the word GMT before it, zone_gap between. The time is one group and the zone the other, and the room at the left, between the two and at the right is the same, out to side on both sides, whatever the two are just then as wide as. The date stands over the time that belongs to it, under the switch that sets both. half_px: the height of AM or PM, words_px: of the word GMT. With Set Automatically on the same two wheels are time_px high, show nothing beside the one in front and can't be turned. AM or PM stands half_gap after the minute, whose half is digit of its letters' height. What a switch changes moves as change says. The date has a page of its own: day, month and year, three such wheels side by side, their middles at date_x and date_y, date_wide across. half_x: how far from a wheel's middle AM or PM begins on the page that asks for all five rows (the recorder's). Parts of the radius from the middle, px as elsewhere"
 },
 "swipes": {
  "px": 24, "low_px": 20, "words_y": -0.14, "low_y": 0.15, "arrow_y": [-0.767, -0.65], "next_r": 0.28, "quiet": 0.3, "times": 2,
  "note": "The first steps, after the first setup of Jonemo (shared/menu.js swipes): the middle of the words and of the line under them, the way of the arrow at the top edge, the same as that of home_top, at the bottom edge turned over, the size of the first page's circle, how much of the circles of Settings shows while the lesson is over them, and how many times in all it is there. Parts of the radius from the middle, px as elsewhere"
 },
 "spin": {
  "n": 64, "hub": 70, "least": 2, "push": 60, "full": 1300, "turns": [6, 13], "window_s": 0.1, "short_s": 0.03, "late_s": 0.12, "against_s": 0.12, "still_s": 0.15, "held": 0.02, "drag": 0.55, "rub": 40, "rest": 8, "most": 9000, "back_s": 0.14, "seen": { "step": 48, "fast": 1500, "catch_s": 0.5, "soon_s": 0.12 }, "edge": 0.9, "blur": [150, 420], "pegs": { "reach": 4.7, "hz": 7, "damp": 0.22 },
  "look": { "in": 110, "out": 153, "lane": 127, "px": 18, "size": 0.8, "shade": [0.1, 0.36], "peg_at": 147, "peg_r": 2.3, "peg_ink": 0.8, "rim": 0.5, "tip_at": 170, "tip": 29, "tip_w": 9.5 },
  "roll": { "high": 62, "fade": 20, "speed": [4, 12], "smear": [4, 34], "ink": 0.85 },
  "say": { "title_y": -72, "title_px": 16, "at_y": -48, "at_px": 20, "number_y": -8, "number_px": 48, "last_y": 30, "last_px": 16, "hint_y": 60, "hint_px": 16, "w": 190 },
  "note": "roll: while the wheel goes too fast for its number to be read, blur, a strip of numbers rolls through its place like in a slot machine, the way that the wheel goes: the height of that place and how far it fades out at its top and bottom, px, how many numbers pass each second and by how many px they are smeared, at blur[0] and at full, and their ink. The wheel of Spin a seed, only on Jonemo (main/spin_wheel.h turns it, main/spin_ring.c draws it). Degrees and seconds. n: its numbers. Under the finger it goes with it, exactly; hub: nearer to the middle than so many pixels it goes as if the finger were there. push: a finger faster than that over the last window_s throws it, by turns[0] whole turns, up to turns[1] at full, and by chance up to one more; swipes the same way add up. Anything slower is no spin, and it goes back to where it stood in back_s; short_s: a hit of only one or two readings counts as at least this long; late_s: a finger that rested longer before it left throws nothing; least: a smaller way is only a touch. against_s: how fast a finger that goes the other way takes it along; still_s, held: a finger that rests so long stops it, down to that part of its speed each second. drag, rub: what slows it, a part of its speed each second and so much more; rest: at this speed it stands, and the number counts. seen: however fast it is, it is drawn turning by step degrees a picture and fast a second at most, so that one sees it turn; what that leaves behind it catches up in catch_s while it slows down, in soon_s under a finger. edge: a swipe up over the ring turns it, and only one from the home bar, so far from the middle in radii, goes back. blur: from there to there the number in the middle goes; the wheel itself is smeared by as far as it turned since the last picture. pegs: reach: how far from the middle, in pixels, a peg meets the pointer; hz, damp: how it springs back once the peg has passed. look, in pixels of the 360 glass: in, out: the ring's inner and outer edge; lane: how far from the middle the numbers stand, each on its side, px their size, size: how much of it, so that they have air between them; shade: how much ink the ring has on its dark and on its light side; peg_at, peg_r, peg_ink: the pegs between the numbers; rim: the line at both edges; tip_at, tip, tip_w: the pointer, outside the ring at the top: how far from the middle it is held, how long it is from there down, half its width there. say: what stands in the middle: the page's name, which spin it is, the number at the pointer, the last few, and what to do; their middles and sizes, and how wide they may be"
 },
 "join": {
  "title_y": -0.587, "title_px": 20, "y": -0.07, "high": 1.02, "step_deg": 18, "beside": 0.5, "mag": 1.3, "wide": 1.5, "band": 0.489, "again_x": 0.81, "again_y": -0.07, "again_r": 0.156, "again_px": 26,
  "note": "Connect to Wi-Fi, on Jonemo: the wheel with the names (y, high, wide: its middle and its size), step_deg from one to the next, those beside the middle at beside of their ink, the middle one mag times as big and on a band, darker than the page under light names and lighter under dark ones, that is band high and fades out to nothing above and below; at the right edge beside the middle name, where the glass is widest, its middle at again_x and again_y, the sign that looks again, alone, with a circle's room for the finger; under it the next step, over the foot. Parts of the glass's radius"
 },
 "itself": {
  "sign_y": -0.67, "sign_px": 44, "says_y": -0.42, "ask_y": -0.1,
  "note": "The page once a Wi-Fi is joined, until it was answered: a check, that it is connected, and whether new versions may go on by themselves. Middles, parts of the glass's radius from its own"
 },
 "update": {
  "title_y": -136, "version_y": -106, "when_y": -79, "have_y": -56, "what_y": -28, "part_y": 7, "mark": 74, "mark_y": 32, "got_y": 50, "left_y": 79, "swipe_y": 137, "swipe_low_y": 55, "closes_y": -36,
  "note": "The page where a new version comes, only on Jonemo: the middle of each of its rows, in px of the 360 glass from its middle. title, version, when it was released, the one the device has; then what goes on and how far it is, how much has come and how fast, left: how long it still takes, and how to call it off, in two rows near the lower edge, or swipe_low_y while Update now lies there; closes: what is said over Update and Not now"
 },
 "offer": { "auto_y": -0.11, "note": "The page with Install and Not now: the switch for Auto update, its middle, a part of the glass's radius" },
 "low_circle": {
  "r": 1.11, "top": 0.59, "word_y": 0.75, "px": 20, "off": 0.22, "off_word": 0.5, "edge_px": 15, "edge": [0.1, 0.5], "edge_off": [0.12, 0.55], "line": [0.3, 1.5],
  "note": "Under a keyboard, the circle that comes up from the bottom edge and does what the page is for, with its word on it (Connect, Next): its radius, how far down its top is and the middle of its word, in radii of the glass. On every other page the one button is a circle of its own, one_button, that falls in, rests at the foot and can be carried; off: how much of its light it keeps while there is nothing for it to do, off_word: how much its word does. Its edge gets darker toward its rim over edge_px, never lighter: by how much halfway and at the end, edge_off: while it is faded, with a thin line (how much light, how wide) round it. A swipe up that starts on it still goes back"
 },
 "one_button": { "r": 0.2222, "air": 0.028, "note": "The one button of a page that has no keyboard, as Next, Update now or Preview: its radius, and the least air between it where it rests and the words over it, in radii of the glass." },
 "unfold": { "ms": 420, "over": 0.6, "up": 18, "from": 26, "gap": 6, "sign": [4, 7.5], "line": 2.2, "sign_gap": 9, "touch": 16, "note": "On the device: an arrow before a page's heading says that there is more. A tap anywhere on that line turns the arrow down, takes the heading to the top of the page and unfolds the long text under it, in place of the short one, over the circles, which stay (unfolds in main/ui.c); another tap, or the way back, folds it. sign: how far the arrow's point is from its two ends, across and along, line: how thick it is, sign_gap: between it and the heading, touch: how far over and under the heading a finger still counts. ms: how long that takes, and folding again; over: so much of it the short text takes to go and the long one to come, the one begins while the other still goes; up: so far the short one rises on its way, from: so far under its place the long one starts, gap: between it and the title, in px of 360" },
 "screen_test": { "show_s": 10, "r": [42, 39, 36, 33], "gap": 4, "late_ms": 110, "px": 14, "name_y": -84, "says_y": -52, "says_w": 260, "again_s": 1.5,
  "note": "The first page of all, on the device: one of the two screen settings is sharp and the other may be blurred, each shows for show_s. Four circles of one color fall in, bounce and come to rest at the foot of the glass, side by side, gap between them, each late_ms after the one before, with the numbers 1 to 4; tapped in that order they keep the setting that shows. Which circle has which number and where it lies is another with each setting and after a wrong tap, which starts over and says so for again_s; a right one gives the setting its whole time anew. px: so small are the numbers that the wrong setting, which draws every shape in bands and three times, leaves nothing of them to read. r: how big the four are; name_y, says_y: the tops of the page's name and of the lines under it, in px from the middle, says_w: how wide those may be." },
 "glass": { "edge": 179, "note": "The edge of the round glass, 180 from its middle to where it ends: everything that falls, flies or bounces about turns round where its own edge comes that far, in px of the 360 glass. One piece of code for all of it, main/edge.h on Jonemo and js/edge.js in the web app: the circles of every page, the two that are held, the game, the dust, and whoever crosses the screensaver. The air between two circles is another thing: map fall gap" },
 "roam": { "speed": [150, 260], "calm": 0.5, "turn": 0.55, "widest": 1.15, "gap": 3, "away": 110, "both": { "r": [38, 30], "at": [[62, 84], [-66, 96]], "stays_s": 10, "hold_s": [5, 2], "out": { "r": 62, "w": 8, "track": 0.25, "grows": 260, "disc": 22, "px": 28, "edge": 174 }, "slack": 10, "check": 1.2 },
  "note": "A circle that must not be hit by chance: main/roam.c on Jonemo, js/roam.js in the web app. It goes straight on like a ball, in px of the 360 glass a second, speed from the one to the other, and at the glass's edge (glass), at the words over it and at the other ball it bounces off, turned by up to turn more or less than a mirror would, never flatter to the edge than widest, in radians from straight in, and at a new speed. calm: how much slower one goes that is meant to be hit without haste, beside gap: the air between two, away: how far off it turns up again at least where it changes its place. both: two of them that are both to be held, one after the other, as before a reset, r and where they start; they go over the whole glass, over the words too. hold_s: how long each: the first for what is lost for good, the second for the lighter questions; let go sooner it starts again. out: what comes while one is held, and all the rest of the page stays as it is: a ring round the finger, r its radius, w thick, track its empty part, which the other circle bounces off, and on the ring a small disc with the seconds left, px high: disc its radius, its middle where it covers as little of the page's words and of his eyes as can be and is not under the hand, its edge never further than edge from the glass's middle. The ring pushes the other circle away as it grows, by grows px a second. The first one that is done stands still for stays_s, slack: so far outside a finger still counts, check: how big the sign on the one that is done. Since they fly over the words, those are a short heading and one line of some four words; what has to be known first stands on a page before, where nothing moves" },
 "erase": {
  "hold_s": 5, "count_s": 10, "empty_s": 0.35,
  "rows": { "x": [-0.68, 0.58], "y": -0.32, "step": 0.267, "px": 18.5, "switch": 1.07, "off": 0.4 },
  "button": { "y": 0.635, "r": 0.267, "off": 0.5 }, "hold": { "y": 0.6, "r": 0.22 },
  "ring": { "out": 0.061, "w": 0.039, "track": 0.22 }, "count": { "y": -0.45, "px": 30, "lose_y": -0.24, "lose_px": 19, "lose_w": 1.72 },
  "says": { "y": -0.44, "px": 30, "left_y": -0.14, "left_px": 50, "let_y": -0.3 },
  "note": "Settings > General > Reset, and a wallet's own Delete (shared/menu.js reset), on the web app and on Jonemo. hold_s: how long a button is held that confirms something, such as to sign a payment on the puck: one length for every such hold; a reset has two circles in its place, roam both; count_s: how long that can still be called off after it, which only Reset has. empty_s: how fast the ring empties when it is let go too early. rows: the switches, x their words' left edge and the switch's middle, y the first one's middle, step to the next, switch: how much bigger than a switch among signs, off: how much of one shows that can't be used now. button: Reset, and how much of it shows while nothing is picked; hold: the one that is held, and Press to cancel reset after it. ring: round it, out from its edge to the ring's middle, w its line, track how much of it shows where it is empty; it fills clockwise from the top while it is held and runs back while it counts. count: Resetting in and the number, on one row under his eyes, and what is lost: lose_y the middle of its first row, lose_w the most it is wide. says: what stands in the upper half while it is held, clear of the finger: Keep holding with the seconds that are left at left_y, then Let go now at let_y. Both circles stand on the home bar, the held one with its ring. Lengths are parts of the circle's radius from its middle, px as elsewhere"
 },
 "sign_at": {
  "words": [[-0.4, 0.5], [0.08, 0.5]], "over_area": [[-0.4, 0.43], [0.4, 0.43]], "pair": [[-0.47, 0.13], [0.47, 0.13]], "list": [-0.67, 0.03], "story": [-0.52, 0.44], "play": [0, 0.14], "pay": [0, 0.2], "low": [0, 0.45], "page": [0, 0.48], "send": [0.67, -0.06], "eye": [-0.74, -0.15], "under_code": [0, 0.6], "record": [[0, 0.15], [0.5, 0.36]],
  "note": "Where a sign stands on a page that has no rows of signs, in radii of the screen from its middle. words: under a story or a list of words, another and Copy, the circle that goes on is in the corner beside them; over_area: the same where the arc is the button; pair: two under a field; list: beside a list of words on the puck, other ones; story: on the puck, another story; play: the one that plays to Jonemo; pay: the same under a payment's own words; page: on the pages to read; send: beside the amount; eye: left of a passphrase, which is dots until it is tapped, the side it has on Jonemo's keyboard too; under_code: under the watch key's code; record: Play and Save on the page of one recording"
 },
 "fine": { "least": 4.5, "note": "Small writing: at least this much contrast with what it stands on. Bigger writing and the pictures keep the palette's own ink" },
 "signs": { "icon": 25, "line": 1.7, "top": -0.4, "row": 0.35, "row_full": 0.285, "across": 3, "x2": 0.8, "x2_one": 0.9, "x3": 0.6, "wide": 0.72, "under": 0.21, "r": 0.15, "name_y": 0.145, "name_px": 16.71, "switch": [44, 25], "pick_r": 12.5, "word_px": 16.71, "word_pad": 9, "words_most": 172, "step_px": 19, "sign": 1.35, "flat": { "size": 0.72, "gap": 7, "high": 0.2 }, "big": 2.4, "big_y": 41, "gives": 0.28, "off": 0.3, "tap": [0.28, 0.17, 0.05], "spring_ms": 420, "list": { "top": -0.47, "lower": 0.04, "row": 0.128, "wide": 0.6, "beside": 0.42, "high": 0.27, "under": 0.08, "px": 18.8, "size": 0.86 },
  "flat_note": "flat: a sign in a row of its own, its icon so much smaller and its name right beside it, gap between them",
  "note": "What does its one thing right there, beside the circles, which open a screen (shared/menu.js kinds): icon, line: how high one of sign_icons is, and its line on a square of 24; a sign, a switch, a pick or a step, in rows of up to across under the screen's name. top, row (row_full where the page has no room for that), x2, x3 (from one to the next in a row of two or of three), wide, under (how far below a row the circles stay), r (where a finger counts), name_y: in radii of the screen from its middle; the rest px in a circle of 376; big, big_y: a sign that is to be hit in a hurry, and how far under it its name stands; word_px, word_pad: the letters of a pick between whole words, and the air on each side of one, all of them no wider than words_most; off: how much of a pick is seen that does nothing just now; gives, spring_ms: how much smaller it is under a finger, and how long it takes to spring back. list: signs that stand one over the other (row in shared/menu.js), the name at the left and the switch at the right: the first one's middle, from one to the next, half of how wide it is, beside, high: from one to the next of those that stand side by side under a row, and from their middle to the next row, and how far under the last the circles stay; px: its letters; size: its switch, a part of the others'"
 },
 "bulb": {
  "y": -146, "size": 34, "lock": 22, "lock_y": -156, "low": 132, "low_size": 30, "lock_up": 2.4, "lock_side": 2.2, "clear": 1.6, "room": [-122, 90], "tap": 44, "fade_s": 0.35, "in_s": 0.09, "out_s": 0.17,
  "lock_ms": 380, "says_s": 3, "says_w": 262,
  "note": "The bulb that a finger over his show brings up at the top, and the lock that stands just above the home bar once the PIN is asked for, only on the puck (main/bulb.c): sign_icons bulb, bulb_lit and lock. The home bar comes with them, at its own place, where there is one. All of it goes with the line; a lit bulb stays. What a clock has there gives way to them. A tap on the bulb goes to the next of its three steps, each until the show is left: off, the light dims and the device locks as the settings say; low (sign_icons bulb_low, three rays), the light dims and stays dimmed, and nothing turns off or locks; high (bulb_lit, five rays), the light stays up and nothing locks. It says which for says_s, in the place of the line (wake words_y), with the real times, in smaller letters where the words are wider than says_w. size high and wide with its middle y under the middle of the 360 glass; low, low_size: the same of that lock; room: he goes on between the two numbers while the line is up; clear: so much wider its ground's color round it, on its square of 24; tap: a finger counts so far beside it, and above; tapped, it draws in for in_s, changes and comes back in out_s. lock, lock_y: the lock's size and its middle on the PIN's page; open, its bow stands higher by lock_up and is swung round its right leg to the other side, the left leg in the air, and all of it stands lock_side further left, so that it stays in the middle, on that square; with the right PIN it opens, and lock_ms later the page is left"
 },
 "wallets": {
  "looks": ["Burgundy", "Sage", "Lavender", "Glacier", "Silver", "Citrus"], "r": 58, "name_most": 18,
  "note": "Settings > Security > Wallets, while there is more than one. looks: the color of each wallet's circle, in turn, light with dark writing for the one that is open and the other way round for the rest; r: its size, px in a circle of 360; name_most: letters in a name"
 },
 "show": {
  "behind": 0.5, "behind_size": 0.6, "fade_ms": 1100, "move_ms": 2600, "back_ms": 800, "sure_s": 1,
  "wake": { "words_y": 101, "clears": [12, 5, 9], "room": 90, "px": 18, "pace": 11, "stay_s": 3, "says_s": 3, "says_fade_s": 0.35, "still": 9, "swipe": 26, "slant": 0.45, "far": 72, "twice_ms": 400 },
  "bounce": { "small": 62, "size": [0.6, 0.85], "past": 8, "speed": 93.6, "start": 45, "each_s": 20, "for_s": 10, "small_s": 1.4, "back_s": 1.6, "quick_s": 0.5, "grip": 0.55, "slow": 0.03, "rough": 0.26, "least": 0.33, "most": 0.8, "roll": [0.4, 1.9], "give": 0.135, "pull": 12, "wide": 0.5, "deep": 38, "side": 0.55, "ring": 21, "calm": 6.5, "back": 0.3 },
  "note": "How his screensaver show comes out of a screen and goes back into it. behind: the clock he plays over, as much of his own ink; behind_size: how big he is there, all the time, in his story and on his way across. fade: the circles, arcs and words fade into the page, his eyes stay; move: then they go slowly to the middle; back: after a tap, his eyes go back to their place and the rest fades in. sure_s: in its first seconds, while the page is still fading, any touch ends it at once; wake: how to wake him, once a finger has come over him (js/circle-wake.js, main/wake.c): one line words_y under the middle, px high, near the bottom, where the finger starts; he goes on over room, as big as fits there, so nothing lies on him; on Jonemo a clock keeps its size, so over one the line stands clock_up higher, clear of its marks, and the clock fades under it: clears, so far over and under its middle, so far past its ends, and over so many px; pace: how fast it comes and goes; stay_s: how long it stays with no finger on it; still: less is a tap; swipe: with the line there, a finger that goes so far up or down wakes him, however slanted down to slant; far: one that pulls from above to so far under the middle does at once; twice_ms: a second tap within that, from one press to the next, does too; bounce: he goes across the glass and bounces off its edge (js/bounce.js, main/bounce.c). small: how far he then goes from his own middle, with size the least and most of his usual one; speed: points a second; start: how far beside the middle he sets out; for_s, small_s, back_s: so long he is on his way, gets small, and comes back, quick_s when a touch ends it; past: so far his outermost point goes out over the edge before he turns round, and is pushed in there, so that he lies against the edge with a good part of him and not with a tip alone; grip: how well it holds him, slow: of his spin lost in a second; rough: how much of the angle is chance, in radians, least and most: off straight; roll: how much of a full roll it gives him, by chance; give: how long his way into it would take him at full speed; pull: how fast it eases him in when another part turns into it; wide, deep, side: how far round the glass the dent goes, in radians, how far into him, and how much he widens there; ring, calm, back: how he springs back"
 },
 "checks": {
  "unit": 46, "mark": [[-16, 1], [-4.5, 12.5], [16.5, -11.5]], "pen": 6.5, "faint": 0.2, "name": 0.7, "fixed": 0.5, "ms": 520, "fill": 0.45, "pop": [1.36, 0.92],
  "note": "A check mark, the same everywhere, with no box round it. Not chosen it is there too, only faint, nearly the page's own color; chosen, it draws itself over that in the page's ink, and as it is whole it swells past its size, comes back a little under it and settles; taken away, it only goes dark. fill: so much of the time it draws itself, pop: the two sizes. mark, pen: its three points and how thick it is, on a square of unit, from its middle; faint: how much of the ink one has that isn't chosen, name: and the name beside it; fixed: how much of it one has that is always chosen, a switch that is always on too: half way between the page's two colors; ms: how long it takes"
 },
 "live": {
  "title_y": -0.76, "title_px": 23,
  "saver": { "rows": [-0.5, -0.2, 0.1, 0.38], "wheel": [0.27, 45, 0.3], "gap": 0.105, "mark": 0.13, "wide": 0.72, "px": 20, "name_px": 20, "arrow": [0.045, 0.026, 0.045, 0.014], "off": 0.32, "small": 0.86 },
  "clocks": { "stand": [0, 0, 1], "name_y": 0.655, "name_px": 20, "dots_y": 0.55, "stays_s": 2, "fades_s": 0.4, "veil": { "low": [0.32, 0.5], "side": [0.62, 0.82], "tall": [0.44, 0.24], "much": 1 }, "dot": [0.016, 0.07], "off": 0.35, "go": 0.16, "end": 0.3, "from": 1.3, "pace": 11, "secs": { "x": 0.87, "step": 0.2, "px": 16, "ink": 0.75, "y": 0.79, "sign": [0.036, 0.018, 0.012], "sign_gap": 0.075 } },
  "avatars": { "stand": [0, -0.2, 0.55], "name_y": 0.3, "dots_y": 0.395, "circles": [[-0.33, 0.68, 0.2], [0.24, 0.68, 0.24]], "shades": [0.4, 1] },
  "hands": { "beside": 1.15, "low": 1.5, "room": 1.3 },
  "parts": { "stand": [0.08, 0.06, 0.72], "wheel": [-0.39, 0.05, 1.0, 22], "veil": [0.75, -0.85, 0.1], "high": 1.42, "step_deg": 20, "first": 3, "mark": 1.15 }, "page_wheel": [0, 0.12, 0.7, 24],
  "front": { "size": 0.5, "stays_s": 9 },
  "small": { "high": 1.5, "pen": 0.15, "gap": 0.17, "colon": 0.34, "dot": 0.09 },
  "note": "front: My avatar or Random with a clock: his head stands in front of it, so much of the size that it has as it crosses the glass without one, all the time, as large as Jonemo's is there, and stays_s in the middle before he goes across once more. hands: Jonemo's on Parts, in radii of an eye: beside: from how far out he goes to the middle of each, low: under his eyes, room: how far out they may be, in radii of the glass before stand makes all of it smaller. parts.veil: the page's color over him under the wheel, how much at its edge, from there to where nothing is left of it. Pages that lay themselves out, in parts of the circle's radius from its middle. title_y: the name's middle, title_px: its letters in the web app. saver: Settings > Display > Screensaver, four rows: rows: the middle of each, wheel: no higher than from one row to the next, the degrees from one of its words to the next and the ink of those beside the front one, gap: how far from the glass's middle line the names end, in letters of name_px, and the values begin on its other side; mark: how large the check mark between them is, on that line; wide: how wide a wheel is, which has words of px; arrow: the sign after a name that opens its page: from the word to it, half its width, half its height, its pen; off, small: how much of the ink and of its size a wheel has whose switch is off. The next three are live, which means that behind all that stands on one somebody is drawn, alive, at stand: x, y and how big. clocks: the page Clock: the clock as it stands on the screensaver, and over it its name and a dot for each, dot: its radius and from one to the next, off: how much of the ink those of the others have; go: so far a finger goes for the next one, end: so much of its way counts where there is none; the new one comes in from that far beside (from) and eases to its place (pace). secs: the seconds, which a finger up or down changes, one way each step of its way: a column of dots at x, as the row has them, and over and under it a small sign that says up and down: half its width, its height, its pen, and sign_gap from the last dot; the way's name stands under the clock's at y, in letters of px with ink of the page's ink. All that is written there shows for stays_s after the page opens and after each touch, then goes in fades_s; under it the page's own color lies over the clock, much of it, softly from the first to the second number of low downwards, of side outwards, as high there as tall. avatars: Settings > Avatar, circles: x, y and radius of each, shades: how much of the page's ink each has in it, the rest is the page. parts: Settings > Avatar > Parts, wheel: x, y, how wide and the px of its words, high: how high it is, step_deg: from one name to the next on it, first: the one in front at first, so that there are some on both sides, and mark: how big the check mark at each name is against its words. page_wheel: the wheel of On every page, which is no live page. small: the time in small digits in place of his eyes: how high, in radii of an eye, and the pen, the gaps, the colon and its dots in parts of that"
 },

 "eyelids": {
  "open_y": -1.25,
  "side_y": 0.12,
  "middle_y": 0.8,
  "reach": 1.02,
  "line": [0.08, 0.19],
  "line_end": 0.87,
  "clear_from": 0.8,
  "blink_down_ms": 160,
  "blink_up_ms": 200,
  "sleep_ms": 1500,
  "wake_ms": 280,
  "note": "In place of the two visors that met in the middle. One lid from above, in radii of the eye from its middle, down being more. Its lower edge is a curve that hangs down: at u across it is at middle + (side - middle) * (u / reach) squared, where side and middle go from open_y (out of sight above) to side_y and middle_y as the lid shuts, along t * t * (3 - 2 * t) of its time. Above the edge the eye is the background's own colour, exactly as it is behind it; from clear_from on, the last of the eye under the edge fades to it too, so a shut eye is only the edge. The edge is a line in the eye's colour, its width going between the two of line, with round ends at line_end across. For a blink and for sleep"
 },
 "look": {
  "hold_ms": 6000,
  "near": 0.3333,
  "pace": 9,
  "ease": 24,
  "glance_ms": [1200, 3600],
  "blink_ms": [2500, 6500],
  "note": "Where his eyes look, on Home and in the arc back to Home. They follow a finger and stay on the last spot it touched for hold_ms, the time standing still during a move from screen to screen; nearer than near of the circle's radius they don't look all the way. Then they glance about, each glance for glance_ms, with a blink every blink_ms. pace and ease: how fast they follow, a second, in two steps"
 },
 "change": { "ms": 300, "slide": 9, "swell": 0.1, "anew": 0.9, "comes": 0.5,
  "note": "What a switch changes on its page visibly moves, in one short motion of ms that is the same everywhere: what is new comes in from slide px beside or under its place, what goes leaves the same way; a small word grows in from nothing and shrinks away; a number on a wheel rolls to the next; what only got more room swells by so much of its size and comes back; what looks another way from then on, as a whole page in other colors, grows back from anew of its size, and a picture with somebody or something more or less in it from comes of it. px on the 360 glass"
 },
 "keep_page": { "x": 32, "lock_x": 220, "y": 130, "row": 34, "says_y": 240, "switch": 0.78, "gap": 7, "px": 18, "off": 0.7, "ms": 280, "come_ms": 240, "come_px": 14, "wiggle_px": 7, "wiggle_ms": 380,
  "note": "The setup's page on where the seed phrase is kept, only on Jonemo: three rows, the first one's middle at y, each with a switch at x, so much of a switch's size among signs, gap, and its words; on the last two a second switch, Locked, at lock_x, once the first one is on: it comes from come_px further left within come_ms. off: how much shows of the words beside one that is off, ms: how long a switch takes. Under them, from says_y on, what the row that was tapped last means. The first one is always on: it only shakes, wiggle_px to each side, when it is tapped."
 },
 "lines": { "when_px": 16,
  "gap": 8, "block": 12, "list": 6, "tab": 10,
  "note": "The room between lines of text that stand one under the other, px on the 360 glass, in one place for every page. gap: from a line to the next line that belongs to it; block: from one block of lines to the next; list: between the rows of a list; tab: between the columns of rows that line up, as in About; rows with only a name and what is said of it, as the versions on Software update and when a version was signed on the page after an update, meet at the middle of the glass and spread outwards from there, with that much between them. First on it: the page after an update"
 },
 "arcs": {
  "note": "The four arcs at the edge of the circle are the bottom arc, the top arc, the left arc and the right arc. Only the bottom arc is used now: every Back is in it, and no Back is a small circle anywhere. The top, left and right arcs are kept for later."
 }
};
/* END-SHARED-STYLES-JSON */
