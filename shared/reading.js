/* What there is to read on About, once for the web app and Jonemo. The web app reads window.SHARED_READING; Jonemo's build reads the JSON between the two
   SHARED-READING-JSON lines (puck-firmware/tools/reading_data.mjs). */
/* SHARED-READING-JSON */
window.SHARED_READING = {
 "about": "What the row Why is Jonemo safe? on About opens, for the web app and Jonemo: each part a few short sentences. On Jonemo the opened row scrolls, and only then. seed_words, online, offline: what the arrow before a heading unfolds on the setup's pages about the seed phrase and about going online. lead: a first part that says it all in short, in larger letters. on: where it stands",
 "why_safe": [
  {"p": "Your phrase and your keys are worked out in this page, on this device. The page never sends them anywhere.", "on": ["web"]},
  {"p": "The page goes online to look for a new version, to see what is on your addresses, and to send a payment. The sites it asks see your addresses, never your phrase or your keys.", "on": ["web"]},
  {"p": "For the most safety, use an old phone. Open this page there once, for a minute, then leave it in airplane mode for good. The page opens without internet from then on, makes wallets and signs payments. Your other phone makes each payment and sends it. Between the two it travels as QR codes, or there as sound that only the two can understand.", "on": ["web"]},
  {"p": "Write your phrase on paper. The paper is the backup if this device breaks or gets lost.", "on": ["web"]},
  {"p": "Your phrase and your keys are made on the device. They leave it only when you ask for a copy.", "on": ["puck"]},
  {"p": "Another device makes a payment and plays it to this one as sound. This one shows what it pays and to whom. It signs only when you hold the button, and shows the signed payment as a QR code for the other device to send.", "on": ["puck"], "needs": "mic"},
  {"p": "With Wi-Fi it looks for new software and for what is on your addresses. The sites it asks see those addresses, never your phrase or your keys. Without Wi-Fi it only leaves the amounts out.", "on": ["puck"]},
  {"p": "New software that it finds over Wi-Fi is taken only if it is signed with Jonemo’s own key.", "on": ["puck"]},
  {"p": "Write your phrase on paper. The paper is the backup if the device breaks or gets lost.", "on": ["puck"]},
  {"p": "The code is open source, and every library is fixed to one published version, so anyone can check it.", "on": ["web", "puck"]}
 ],
 "seed_words": [
  {"p": "Your words are\nyour \"seed phrase\".\nThe seed phrase is turned into your seed, a string of 128 characters.\nThe seed makes your private keys, which let you send coins.\nEach private key makes its public address, which lets you receive coins.\nAny mistake or change in your words changes everything.", "on": ["puck"], "lead": true},
  {"p": "Standard seed phrases are 12 to 24 random words. Jonemo can also make them from your own text, or from a story or a poem that it generates for you.", "on": ["puck"]},
  {"p": "You can add a passphrase, so found words alone aren’t enough.", "on": ["puck"]},
  {"p": "It only goes one way. Nobody can get from your public address to your private key, or from a key to your seed.", "on": ["puck"]},
  {"p": "The same words always make the same seed. A copy of your words on paper is the best backup of your coins.", "on": ["puck"]}
 ],
 "online": [
  {"p": "No: offline is safer.", "on": ["puck"], "lead": true},
  {"p": "In cold storage, this device never joins a Wi-Fi. Another one, a phone or a computer, goes online for it.", "on": ["puck"]},
  {"p": "That one only ever gets your watch key. With it, it sees your coins and prepares a payment, but it can't spend anything.", "on": ["puck"]},
  {"p": "This device shows you the payment and signs it once you agree. Your words and your private keys never leave it.", "on": ["puck"]},
  {"p": "To update an offline device: reset it, go online, update, and reset it again. Then enter your words from your paper.", "on": ["puck"]},
  {"p": "You can go online later, in Settings. To be offline again after that, reset the device and make a new seed phrase. The old one was online.", "on": ["puck"]},
  {"p": "Yes: online is easier.", "on": ["puck"], "lead": true},
  {"p": "Online, this device shows your amounts by itself. A payment is still made and sent on your phone or computer, and signed here.", "on": ["puck"]},
  {"p": "The risk: your private keys are on a device that is on the internet. Through a fault in the software, somebody far away could get at them.", "on": ["puck"]}
 ]
};
/* END-SHARED-READING-JSON */
