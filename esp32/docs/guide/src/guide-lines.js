/* All his lines in one place, for the puck and the web app (task 11, Ofir 2026-12-26 07:43: "he could actually be a mentor and somebody that helps you move around the
   interface and gives you instructions"). To go beside shared/menu.js as shared/guide.js when it is built; the puck's build reads the JSON between the marks.
   Rules: two lines at most, 25 letters a line at most, one thing to do, said only where there is something to do. What the wallet is made from is always written on paper;
   he never shows it and never asks for it.
   tips: what he goes on to say on that screen while nothing is pressed, one circle after another: its id in shared/menu.js and the two lines, with its name as it stands on it. He looks at
   that circle for as long as he speaks of it (Ofir 08:15: "context aware, like the whatever he says, his eyes follow").
   say: the two lines, broken here by hand so that both builds break them alike. look: what his eyes go to while he says each line (buttons: each one in turn, page: what is
   on the screen, act: the button in the bottom arc, back: Back's arc, you). then: where he looks while the words stay. stay: seconds that the words stay after he has said them, 4 if not given; less where a code waits for them to go. mood: shared/styles.js face.moods, his mouth and eyes only. */
/* SHARED-GUIDE-JSON */
window.SHARED_GUIDE = {
 "setting": { "key": "guide", "label": "Guide", "names": ["Off", "On"], "default": 1 },
 "lines": {
  "home":    { "say": ["Hey there, pick any", "circle to start."], "look": ["buttons", "buttons"], "then": "buttons" },
  "go_on":   { "say": ["Pick any circle", "to go on."], "look": ["buttons", "you"], "then": "buttons" },
  "back":    { "say": ["You can always go back", "with the button below."], "look": ["you", "back"], "then": "back", "stay": 3, "once": "the first screen after Home, after its own line" },
  "create":  { "say": ["Pick where to", "make your words."], "look": ["buttons", "you"], "then": "buttons" },
  "on_puck": { "say": ["Pick a way, then", "write it on paper."], "look": ["buttons", "you"], "then": "buttons" },
  "on_phone":{ "say": ["Make it in the app,", "write it on paper."], "look": ["you", "you"], "then": "buttons" },
  "have":    { "say": ["Take your paper", "and pick a way."], "look": ["you", "buttons"], "then": "buttons" },
  "words":   { "say": ["Write these words", "on paper, in order."], "look": ["page", "you"], "then": "page" },
  "poem":    { "say": ["Write this poem", "on paper."], "look": ["page", "you"], "then": "page" },
  "number":  { "say": ["Write this number", "by your words."], "look": ["page", "you"], "then": "page" },
  "ready":   { "say": ["Make the payment on your", "phone, then press Listen."], "look": ["you", "buttons"], "then": "buttons" },
  "listen":  { "say": ["Scan the next code", "with your phone."], "look": ["you", "you"], "then": "you", "stay": 1.6 },
  "check":   { "say": ["Check every letter,", "then hold to sign."], "look": ["page", "act"], "then": "act" },
  "signed":  { "say": ["Signed. Scan the code", "with your phone."], "look": ["you", "you"], "then": "you", "stay": 1.6, "mood": "glad" },
  "quiet":   { "say": ["I can't hear your phone.", "Turn up its sound."], "look": ["you", "you"], "then": "you", "mood": "care" },
  "missed":  { "say": ["I missed a part.", "Play it once more."], "look": ["you", "you"], "then": "you", "mood": "care" }
 },
 "tips": {
  "home":     { "create": ["Tap Create a wallet", "if you don't have one."], "have": ["Tap I have a wallet", "if you have one."], "settings": ["Tap Settings if you", "want to change things."] },
  "go_on":    { "sign": ["Tap Sign a payment", "to send coins."], "addresses": ["Tap Addresses", "to receive coins."], "watch_key": ["Tap Watch key", "to link your phone."], "settings": ["Tap Settings if you", "want to change things."] },
  "create":   { "on_puck": ["Tap On this puck", "to make them here."], "on_phone": ["Tap On my phone", "to use the app."] },
  "on_puck":  { "any": ["Tap Any text if you", "want a poem."], "spin": ["Tap Spin a seed", "to make it by swiping."], "mnem": ["Tap Mnemonic phrase", "for a list of words."] },
  "on_phone": { "sound": ["Tap Seed by sound", "and play it from there."], "type": ["Tap Type the words", "to type them here."] },
  "have":     { "type_text": ["Tap Type my text", "for a poem on paper."], "type_words": ["Tap Type my words", "for words on paper."], "sound": ["Tap Seed by sound", "to play it from a phone."] }
 }
};
/* SHARED-GUIDE-JSON-END */
