/* What there is to read on About, once for the web app and Jonemo. The web app reads window.SHARED_READING; Jonemo's build reads the JSON between the two
   SHARED-READING-JSON lines (puck-firmware/tools/reading_data.mjs). */
/* SHARED-READING-JSON */
window.SHARED_READING = {
 "about": "What the row Why is Jonemo safe? on About opens, for the web app and Jonemo: each part a few short sentences. On Jonemo the opened row scrolls, and only then. seed_words: what Tell me more opens on the setup's page about the seed phrase. titles: over the text. on: where it stands",
 "why_safe": [
  {"p": "Your phrase and your keys are worked out in this page, on this device. The page never sends them anywhere.", "on": ["web"]},
  {"p": "The page goes online to look for a new version, to see what is on your addresses, and to send a payment. The sites it asks see your addresses, never your phrase or your keys.", "on": ["web"]},
  {"p": "For the most safety, use an old phone or laptop. Open this page there once, then turn its internet off for good. It makes wallets and signs payments offline. Another device makes each payment and sends it, and between the two it travels as QR codes.", "on": ["web"]},
  {"p": "Write your phrase on paper. The paper is the backup if this device breaks or gets lost.", "on": ["web"]},
  {"p": "Your phrase and your keys are made on the device. They leave it only when you ask for a copy.", "on": ["puck"]},
  {"p": "Another device makes a payment and plays it to this one as sound. This one shows what it pays and to whom. It signs only when you hold the button, and shows the signed payment as a QR code for the other device to send.", "on": ["puck"], "needs": "mic"},
  {"p": "With Wi-Fi it looks for new software and for what is on your addresses. The sites it asks see those addresses, never your phrase or your keys. Without Wi-Fi it only leaves the amounts out.", "on": ["puck"]},
  {"p": "New software that it finds over Wi-Fi is taken only if it is signed with Jonemo’s own key.", "on": ["puck"]},
  {"p": "Write your phrase on paper. The paper is the backup if the device breaks or gets lost.", "on": ["puck"]},
  {"p": "The code is open source, and every library is fixed to one published version, so anyone can check it.", "on": ["web", "puck"]}
 ],
 "seed_words": [
  {"p": "Your seed phrase is 12 to 24 words. They are picked at random, or made from your own text, a story or a poem.", "on": ["puck"]},
  {"p": "The words make your seed: 128 characters, 0 to 9 and a to f. A passphrase changes it. A text of your own can make a seed too, without the words. You never have to see it or write it down.", "on": ["puck"]},
  {"p": "The seed makes your private keys. They sign when you send coins.", "on": ["puck"]},
  {"p": "Each private key makes its public key. With that one, anyone can check that you signed.", "on": ["puck"]},
  {"p": "The public keys make your addresses. That’s where your coins come in.", "on": ["puck"]},
  {"p": "It only works downwards. Nobody gets from an address to your private keys, or from a key to your seed.", "on": ["puck"]},
  {"p": "The same words always make the same seed, so your paper brings everything back. Change one word, and you get other keys and other addresses.", "on": ["puck"]}
 ],
 "titles": {"seed_words": "Words, seed, keys"}
};
/* END-SHARED-READING-JSON */
