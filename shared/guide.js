/* All that he says as the guide, in one place for the puck and the web app. It goes beside shared/menu.js as shared/guide.js. The web app reads window.SHARED_GUIDE; the puck's
   build reads the JSON between the marks (docs/guide/build/guide_data.mjs makes core/guide_data.h from it).
   Rules: two lines at most, 25 letters a line at most, broken here by hand so that both builds break them alike; one thing to do; said only where there is something to do.
   What the wallet is made from is always written on paper. He never shows it, says it or asks for it. */
/* SHARED-GUIDE-JSON */
window.SHARED_GUIDE = {
 "about": "lines: id, what he says. say: the lines. look: what his eyes go to while he says each line; then: where they stay while the words stand (circles: each one in turn; circle: the one he names; page: what is on the screen; act: the screen's own button; back: the bottom arc; you: the person). stay: s that the words stand after he has said them, else how.stay. mood: shared/styles.js face.moods, his mouth and eyes only. before: what is on the screen, a code, a story, a wheel, waits until he is done, so that it never stands under his words. tips: what he goes on to say on that screen while nothing is pressed, one circle after another, by its id in shared/menu.js, with its name as it stands on it; he looks at that circle all the while. quiet_tips: circles that he leaves out on purpose, each with the reason. screens: which line belongs to which screen of each build; a screen that is in neither list has none, and he stays away. events: a line for something that happens on a screen, in place of the notice there.",
 "setting": { "key": "guide", "label": "Show tips", "names": ["Off", "On"], "default": 1, "screen": "Settings > Face", "look": ["Indigo", false], "note": "One tap turns it on or off, with no screen of its own. Off: every screen as it was without him" },
 "how": {
  "note": "px of the puck's 360 circle from its middle, down being more; times in s unless a name says ms",
  "home_y": [-112, -87], "home_foot": -74, "eyes_y": -112, "eye_px": 20, "eye_least": 16, "lines_y": [-43, -18], "font_px": [20, 19, 18, 17, 16, 15], "close": 1.25, "higher": [0, -4, -8, -12, -16], "aside": [0, -6, 6, -12, 12, -18, 18, -24, 24], "font_note": "home_foot: on Home his words end there, and all of him, hat and hair too, stays under it wherever the circles leave room for that. the largest that keeps 6 px clear of every circle and of the rim, the lines closer together (close: parts of the letters' size), up to 16 px higher and up to 24 px aside if they must; one size and place for all he says on a screen. eye_least: how small his eyes may be where a circle is near; with less room he stays away",
  "up": 0.5, "mouth_in": 0.16, "word_fade": 0.16, "stay": 4, "tip_stay": 1.5, "between": 0.22, "away": 0.3, "tap": 0.5, "syllable": [0.15, 0.18], "comma": 0.2, "word_gap": 0.05, "syllable_note": "0.15 for one that starts with i or u, 0.18 for the others; the count of syllables: circle-guide.js parts()", "after": 0.12, "glad": 0.7, "wait": 0.3,
  "open": { "a": 0.52, "e": 0.36, "i": 0.22, "o": 0.5, "u": 0.3, "y": 0.22 },
  "springs": { "note": "how fast, and how much it rings (1: not at all); steps of 1/120 s", "up": [8.5, 0.74], "room": [11, 1], "mouth": [20, 0.85], "open": [42, 1], "nod": [17, 0.42], "nod_px_s": 26 },
  "mouth": { "y": 1.95, "w": [0.95, 0.06], "curve": 0.6, "open": 0.95, "line": 0.22, "low": 2.6, "note": "low: how far under his eyes Home keeps room for it, so that it lies on no circle. Home's smile, made small: one line with round ends, in the color of his eyes, open with every syllable, only while he speaks; in radii of his eye: y under the eyes' middle; half its width shut, and what the opening adds; curve: how much it smiles; open: how far a syllable opens it; its line. On Home too, under his eyes" },
  "hand": { "size": [34, 29, 25, 21], "off": 5, "in": 7, "me": [40, -84], "home_me": [50, -6], "middle": 8, "round": 7, "wrist": 0.95, "turns": [0.7, 1.1], "near": 26, "tap_s": 0.32, "again_s": 0.3, "least": -7, "words": [100, -55, -6], "face": [48, -136, -62], "move": [9, 0.82], "grow": [14, 0.7], "home_words": [118, -128, -72], "home_face": [60, -64, -8], "home_mouth": [26, -8, 46], "under": -22, "over": -2,
   "note": "his hand, that points at the circle he names and taps toward it with the word here. size: px to one unit of js/circle-show.js HAND, the first that stands clear; off, in: its finger from the circle's edge at rest, and how far inside when it taps, tap_s long, once more again_s after his words; me: where his hands come from beside his face, home_me on Home, and go back to: the right one for a circle on the left as you see him, the left one for one on the right; middle: a circle so near the middle gets the hand that was there last; round: how far round a circle it may stand, in steps of 10 degrees to each side of the straight way; wrist: where that is, in units below the middle of the hand; turns: how far a wrist bends, radians, and how far that of the other hand, which comes only where a circle leaves no room on its own side; near: so close to him it is put away; least: how much it may cover before he does without it; words, face: what it keeps clear of, half the width, top, foot; move, grow: springs, as above; home_words, home_face, under: the same on Home, where his eyes stay in the middle with the words over them, and home_mouth, his mouth; his hand is lower than under there, and only where it finds no room there (less than over) does it come higher" },
  "often": { "first": 3, "idle": 6, "note": "our pick: a line comes by itself the first 3 times that a screen is opened; after that only when nothing has been touched for 6 s. A line of events always comes. A tap on his eyes says it again" }
 },
 "lines": {
  "home":     { "say": ["Hey there, tap", "a circle to start."], "look": ["circles", "circles"], "then": "circles" },
  "go_on":    { "say": ["Pick any circle", "to go on."], "look": ["circles", "you"], "then": "circles" },
  "pull":     { "say": ["", "Swipe down for settings."], "look": ["circle", "circle"], "then": "circle", "circle": "settings", "stay": 3, "once": "on the first screen, before anything else he says there, each time the app or Jonemo starts, until something was pulled down from the top once; turning Show tips on brings it back. An arrow that moves down goes with it: shared/styles.js home_top. An empty first line: it is one row, the lower one" },
  "up":       { "say": ["On other pages, swipe up", "from below to go back."], "look": ["you", "you"], "then": "circles", "stay": 3, "once": "on the first screen, right after pull, whenever he says that" },
  "back":     { "say": ["Swipe up from the bottom", "to go back."], "look": ["back", "back"], "then": "back", "stay": 3, "once": "on the first screen that is opened from Home, after its own line, until he has said it once" },
  "pad":      { "say": ["Swipe down here", "to move around."], "look": ["back", "back"], "then": "back", "stay": 3, "arc": "Swipe here to move", "arc_s": 5, "once": "on the first screen whose bottom arc has the pad with the arrows, after everything else he says there, until he has said it once. In the web app he says nothing on such pages, so there arc stands in the arc itself for arc_s, in place of the page's name" },
  "create":   { "say": ["Pick where to", "make your words."], "look": ["circles", "you"], "then": "circles" },
  "on_puck":  { "say": ["Pick a way, then", "write it on paper."], "look": ["circles", "you"], "then": "circles" },
  "on_phone": { "say": ["Scan the code to make it", "there, then bring it here."], "look": ["you", "you"], "then": "you", "stay": 1.6, "before": true },
  "ways":     { "say": ["Pick a way, then", "write it on paper."], "look": ["circles", "you"], "then": "circles" },
  "have":     { "say": ["Take your paper", "and pick a way."], "look": ["you", "circles"], "then": "circles" },
  "any":      { "say": ["Make a poem or a story,", "or type your own text."], "look": ["circles", "circles"], "then": "circles" },
  "type":     { "say": ["Type your text, then", "write it on paper."], "look": ["page", "you"], "then": "page", "stay": 1.6, "before": true },
  "story":    { "say": ["Write this text", "on paper."], "look": ["page", "you"], "then": "page", "stay": 1.6, "before": true },
  "word":     { "say": ["Pick another word", "for this one."], "look": ["page", "page"], "then": "page", "stay": 1.6, "before": true },
  "count":    { "say": ["Pick how many words", "you want."], "look": ["circles", "you"], "then": "circles" },
  "count_paper": { "say": ["Count the words", "on your paper."], "look": ["you", "circles"], "then": "circles" },
  "spin":     { "say": ["Swipe round to spin it.", "Every stop counts."], "look": ["page", "you"], "then": "page", "stay": 1.6, "before": true },
  "words":    { "say": ["Write these words", "on paper, in order."], "look": ["page", "you"], "then": "page", "stay": 1.6, "before": true },
  "number":   { "say": ["Write this number", "by your words."], "look": ["page", "you"], "then": "page", "stay": 1.6, "before": true },
  "letters":  { "say": ["Type the first letters,", "then tap your word."], "look": ["page", "page"], "then": "page", "stay": 1.6, "before": true },
  "play_seed":{ "say": ["Scan the code, then", "press Play over there."], "look": ["you", "you"], "then": "you", "stay": 1.6, "before": true },
  "wallet":   { "say": ["This is your wallet.", "Pick any circle."], "look": ["you", "circles"], "then": "circles" },
  "addresses":{ "say": ["Pick a coin to see", "its address."], "look": ["circles", "you"], "then": "circles" },
  "address":  { "say": ["Show this code", "to get paid."], "look": ["you", "you"], "then": "you", "stay": 1.6, "before": true },
  "watch_key":{ "say": ["Not with the camera:", "scan it in Jonemo."], "look": ["you", "you"], "then": "you", "stay": 1.6, "before": true },
  "mywords":  { "say": ["Check these with", "your paper."], "look": ["page", "you"], "then": "page", "stay": 1.6, "before": true },
  "hidden":   { "say": ["Pick how many words,", "then their order."], "look": ["page", "you"], "then": "page", "stay": 1.6, "before": true },
  "hidorder": { "say": ["Write your order", "on paper too."], "look": ["page", "you"], "then": "page", "stay": 1.6, "before": true },
  "passphrase": { "say": ["Write this on paper,", "with your words."], "look": ["page", "you"], "then": "page", "stay": 1.6, "before": true },
  "keyask":   { "say": ["Look around first.", "No one should see it."], "look": ["you", "you"], "then": "act", "mood": "calm" },
  "remove":   { "say": ["Have your paper ready", "before you do this."], "look": ["you", "act"], "then": "you", "mood": "calm" },
  "send":     { "say": ["Say who gets it", "and how much."], "look": ["page", "page"], "then": "page" },
  "sendcheck":{ "say": ["Check every letter", "before you send."], "look": ["page", "act"], "then": "page" },
  "puckpay":  { "say": ["Scan the puck's code,", "then play it the sound."], "look": ["you", "you"], "then": "act" },
  "sent":     { "say": ["It's on its way.", "You're done."], "look": ["you", "you"], "then": "you", "mood": "glad" },
  "scan":     { "say": ["Hold the code", "inside the circle."], "look": ["page", "page"], "then": "page", "stay": 2 },
  "ready":    { "say": ["Create the transaction on", "your phone, then Listen."], "look": ["you", "circles"], "then": "circles", "stay": 1.6, "before": true },
  "listen":   { "say": ["Scan the next code", "in Jonemo on your phone."], "look": ["you", "you"], "then": "you", "stay": 1.6, "before": true },
  "check":    { "say": ["Check every letter,", "then hold to sign."], "look": ["page", "act"], "then": "act" },
  "signed":   { "say": ["Signed. Scan the code", "in Jonemo on your phone."], "look": ["you", "you"], "then": "you", "stay": 1.6, "mood": "glad", "before": true },
  "sent_ask": { "say": ["Has the app sent it?", "Then pick what's next."], "look": ["you", "circles"], "then": "circles" },
  "sound_test": { "say": ["Open the Sound test", "on your phone too."], "look": ["you", "you"], "then": "you", "stay": 1.6, "before": true },
  "mic_setup":{ "say": ["Talk, and keep the one", "that shows your voice."], "look": ["you", "page"], "then": "page", "stay": 1.6, "before": true }
 },
 "events": {
  "quiet":    { "say": ["I can't hear your phone.", "Turn up its sound."], "when": "listening, and nothing heard for 8 s", "mood": "care" },
  "missed":   { "say": ["I missed a part.", "Play it once more."], "when": "listening, the sound ended with parts missing", "mood": "care" },
  "other_key":{ "say": ["That was for another", "code. Scan it again."], "when": "listening, a sound locked with another key", "mood": "care" },
  "not_payment": { "say": ["Not a transaction.", "Try it once more."], "when": "Not a transaction", "mood": "huh" },
  "not_seed": { "say": ["Those aren't seed words.", "Try it once more."], "when": "Not a seed, by sound", "mood": "huh" },
  "no_mic":   { "say": ["My microphone is off.", "Set it up again."], "when": "No microphone", "mood": "care" },
  "wrong_words": { "say": ["Something doesn't match.", "Look at your paper."], "when": "Check the words: the last word doesn't fit the others", "mood": "care" },
  "words_ok": { "say": ["All the words fit.", "Well done."], "when": "Check the words: they fit", "mood": "glad" },
  "no_card":  { "say": ["Put an SD card in,", "and I will go on."], "when": "No SD card", "mood": "huh" },
  "let_go":   { "say": ["Hold it a bit longer", "to sign."], "when": "Hold to sign let go before the bar was full, twice", "mood": "huh" }
 },
 "tips": {
  "home": { "create": ["Tap here to create", "a wallet."], "have": ["Or tap here if you", "already have a wallet."] },
  "home_open": { "wallet": ["Tap here for your wallet,", "its words and its keys."], "addresses": ["Tap here for addresses,", "to receive coins."] },
  "home_kept": { "sign": ["Tap here to sign", "a transaction."], "addresses": ["Tap here for addresses,", "to receive coins."], "watch_key": ["Tap here for a watch key,", "to link your phone."], "wipe": ["Tap here to wipe the puck", "and clear your words."] },
  "wallet": { "addresses": ["Tap here for addresses,", "to receive coins."], "words": ["Tap here for your words,", "to check your paper."], "watch_key": ["Tap here for a watch key,", "for another screen."], "hidden": ["Tap here for a hidden", "wallet, a second one."], "passphrase": ["Tap here to add", "a passphrase."], "remove": ["Tap here to remove it", "from this page."] },
  "create": { "on_puck": ["Tap here to make", "them on the puck."], "on_phone": ["Tap here to make", "them on your phone."] },
  "on_puck": { "any": ["Tap here for a story,", "or a text of your own."], "spin": ["Tap here to spin a seed,", "by swiping."], "mnem": ["Tap here for a mnemonic", "phrase, a list of words."] },
  "ways": { "any": ["Tap here for a story,", "or a text of your own."], "mnem": ["Tap here for a mnemonic", "phrase, a list of words."] },
  "on_phone": { "sound": ["Tap here to take in", "a seed by sound."], "type": ["Tap here to type", "the words."] },
  "have": { "type_text": ["Tap here to type text,", "if you have a story."], "type_words": ["Tap here to type words,", "if they're on your paper."], "sound": ["Tap here to take in", "a seed by sound."] }
 },
 "quiet_tips": {
  "wallet": { "which": "it is there only while a hidden wallet is open, and he doesn't speak of a hidden wallet unasked" },
  "address": { "send": "an icon beside a code, with no name on it", "copy": "the same", "share": "the same", "key": "he never leads anyone to a private key" }
 },
 "screens": {
  "about": "the build's own page id, or the function that makes the screen, and the line. tips_of: whose tips go with it. A screen of settings has its line only; naming each circle there would take too long",
  "web": { "home": "home", "home_open": "go_on", "create": "ways", "any": "any", "story": "story", "type": "type", "word": "word", "count": "count", "words": "words", "mnem": "count", "have": "have", "wallet": "wallet", "addresses": "addresses", "address": "address", "watch_key": "watch_key", "mywords": "mywords", "hidden": "hidden", "hidorder": "hidorder", "passphrase": "passphrase", "keyask": "keyask", "remove": "remove", "send": "send", "sendcheck": "sendcheck", "puckpay": "puckpay", "sent": "sent", "scan": "scan", "sound_test": "sound_test" },
  "puck": { "screen_home": "home", "screen_home, a seed is kept": "go_on", "screen_create": "create", "screen_create_puck": "on_puck", "screen_create_phone": "on_phone", "screen_have": "have", "screen_any_text": "any", "screen_free_text": "type", "screen_story": "story", "screen_new": "count", "screen_spin": "spin", "screen_words": "words", "screen_words, its number": "number", "screen_type_count": "count_paper", "screen_type": "letters", "screen_listen, a seed": "play_seed", "flow_ready": "ready", "screen_listen, a payment": "listen", "screen_check": "check", "screen_qr, signed": "signed", "Sent?": "sent_ask", "watch_key": "watch_key", "screen_addresses": "addresses", "screen_address": "address", "screen_sound_test": "sound_test", "screen_mic_setup": "mic_setup" },
  "tips_of": { "web": { "home": "home", "home_open": "home_open", "create": "ways", "wallet": "wallet" }, "puck": { "screen_home": "home", "screen_home, a seed is kept": "home_kept", "screen_create": "create", "screen_create_puck": "on_puck", "screen_create_phone": "on_phone", "screen_have": "have" } }
 }
};
/* SHARED-GUIDE-JSON-END */
