/* What there is to read on About, once for the web app and Jonemo. The web app reads window.SHARED_READING; Jonemo's build reads the JSON between the two
   SHARED-READING-JSON lines (puck-firmware/tools/reading_data.mjs). */
/* SHARED-READING-JSON */
window.SHARED_READING = {
 "about": "What the row Why is Jonemo safe? on About opens, for the web app and Jonemo: each part a few short sentences. on: where it stands; needs mic: only on a Jonemo with a microphone, which can sign",
 "why_safe": [
  {"p": "Your phrase and your keys are worked out in this page, on this device. The page never sends them anywhere.", "on": ["web"]},
  {"p": "The page goes online to look for a new version, to see what is on your addresses, and to send a payment. The sites it asks see your addresses, never your phrase or your keys.", "on": ["web"]},
  {"p": "For the most safety, use an old phone or laptop. Open this page there once, then turn its internet off for good. It makes wallets and signs payments offline. Another device makes each payment and sends it, and between the two it travels as QR codes.", "on": ["web"]},
  {"p": "Your phrase and your keys are made on the puck. They leave it only when you ask for a copy.", "on": ["puck"]},
  {"p": "Your phone makes a payment and plays it to the puck as sound. The puck shows what it pays and to whom. It signs only when you hold the button, and shows the signed payment as a QR code for your phone to send.", "on": ["puck"], "needs": "mic"},
  {"p": "With Wi-Fi it looks for new software and for what is on your addresses. The sites it asks see those addresses, never your phrase or your keys. Without Wi-Fi it only leaves the amounts out.", "on": ["puck"]},
  {"p": "New software that it finds over Wi-Fi is taken only if it is signed with Jonemo’s own key.", "on": ["puck"]},
  {"p": "Write your phrase on paper. The paper is the backup if this device breaks or gets lost.", "on": ["web"]},
  {"p": "Write your phrase on paper. The paper is the backup if the puck breaks or gets lost.", "on": ["puck"]},
  {"p": "The code is open source, and every library is fixed to one published version, so anyone can check it.", "on": ["web", "puck"]}
 ]
};
/* END-SHARED-READING-JSON */
