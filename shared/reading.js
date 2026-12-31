/* What there is to read on About, once for the web app and Jonemo. The web app reads window.SHARED_READING; Jonemo's build reads the JSON between the two
   SHARED-READING-JSON lines (puck-firmware/tools/reading_data.mjs). */
/* SHARED-READING-JSON */
window.SHARED_READING = {
 "about": "What the row Why is Jonemo safe? on About opens, for the web app and Jonemo: each part a few short sentences, on Jonemo so few that all of it fits on the glass at once. on: where it stands",
 "why_safe": [
  {"p": "Your phrase and your keys are worked out in this page, on this device. The page never sends them anywhere.", "on": ["web"]},
  {"p": "The page goes online to look for a new version, to see what is on your addresses, and to send a payment. The sites it asks see your addresses, never your phrase or your keys.", "on": ["web"]},
  {"p": "For the most safety, use an old phone or laptop. Open this page there once, then turn its internet off for good. It makes wallets and signs payments offline. Another device makes each payment and sends it, and between the two it travels as QR codes.", "on": ["web"]},
  {"p": "Write your phrase on paper. The paper is the backup if this device breaks or gets lost.", "on": ["web"]},
  {"p": "The code is open source, and every library is fixed to one published version, so anyone can check it.", "on": ["web"]},
  {"p": "The seed stays on the puck", "on": ["puck"]},
  {"p": "It signs only while you hold", "on": ["puck"]},
  {"p": "Updates need Jonemo’s own key", "on": ["puck"]},
  {"p": "Anyone can check the code", "on": ["puck"]}
 ]
};
/* END-SHARED-READING-JSON */
