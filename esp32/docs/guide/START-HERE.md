# Him as the guide (task 11): what number 10 found before handing over (Dec 26, 07:46). No page was made.

Ideas of the number 10 session, not Ofir's words:
- Home: his face is already in the middle, so he only gains a mouth while he speaks; the words fit in two lines over his eyes, and he looks at (or points to) each circle on the edge as he names it.
- Other screens: he rises from the bottom arc as a base blue circle over about the lower half, eyes near its top, mouth, then two lines of about 20 px at y 275 and 300 (268 px wide there). The screen he speaks about stays in view over him. A tap sends him down.
- Where he helps, from main/ui.c: Home; "Write it by your words" and "Check the words" (write on paper, then a word that doesn't match); "Ready to sign" / "Check before you sign"; and what goes wrong: "A part was missed, keep playing", "No microphone", "Not a payment".
- Circles are called marbles in the code only.

Ready to reuse, in ../saver-show-tools (copy, don't edit: number 10 still uses them):
- build.js puts the app's own face (js/circle-face.js, with mends) and shared/styles.js into a page. show.js: eyes on springs, talking mouth (`talk`), hands that point (`hand`, `trace`), `see()` for where he looks. suit.js, lash.js: clothes, short lashes.
- Tests in node (jsdom + @napi-rs/canvas): h.cjs, stage.cjs. Notes on cost for the puck: ../saver-show-build.md, "Drawing it on the puck".
- Settled look: only eyes by default; simple strokes, no dark lines; base pair #1C2840 / #C8D3EA; eyes exactly the app's.

Ofir 07:46, in number 10 (cmsg_01GpzAc86abBPbqjReyWm8iEGm7TdNqyamkKpCZ7pDDcYE), his words: "he should appear only with the eyes. But then what we could do is once he speaks something like the instructions, such as click a button to start, then his mouth appears and I guess immediately disappears. So you can see that he has a mouth, but only the eyes stay by default."
