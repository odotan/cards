/* What the pages to read say, once for the web app and Jonemo. The web app reads window.SHARED_READING; Jonemo's build reads the JSON between the two
   SHARED-READING-JSON lines (puck-firmware/tools/reading_data.mjs). */
/* SHARED-READING-JSON */
window.SHARED_READING = {
 "about": "The two pages to read, Phrase or seed? and Why it is safe, for the web app and Jonemo. Each part is one page, turned by a swipe sideways: h its title, p its words. puck: what stands there on Jonemo where the web app's words speak of the page or the phone; needs mic: only on a Jonemo with a microphone, which can sign",
 "phrase_or_seed": [
  {
   "h": "BIP39 words or a phrase of your own",
   "p": "Almost every wallet uses BIP39: 12 or 24 words from one list of 2,048. Jonemo lets you write a phrase that is anything you want, not just words from that list, and it turns that phrase into the 12 or 24 words for you."
  },
  {
   "h": "The phrase makes the seed, never the other way",
   "p": "The same phrase always gives the same 12 or 24 words, on any device and at any time. You can’t go back: the 12 or 24 words never tell anyone your phrase."
  },
  {
   "h": "Why a phrase is better than the seed alone",
   "p": "You choose it, so it can be a sentence you like, a story you edited, or anything long enough. If you lose the 12 or 24 words, type the phrase here again and they come back, for this wallet or any other."
  },
  {
   "h": "Keep both on paper",
   "p": "Write down the phrase and its 12 or 24 words, by hand or printed, and keep them safe. If this page ever goes offline, the words still work in any BIP39 wallet. Keep an offline copy of the page too.",
   "puck": {
    "p": "Write down the phrase and its 12 or 24 words, by hand or printed, and keep them safe. If the puck is ever lost or broken, the words still work in any BIP39 wallet."
   }
  },
  {
   "h": "A simple function anyone can rebuild",
   "p": "The phrase becomes the seed in three steps: make it lower case with single spaces, run PBKDF2-HMAC-SHA256 with the salt hiu-phrase-v1 and 200,000 rounds, and turn the first 16 bytes (32 for 24 words) into BIP39 words. Verify it has the same steps in a few lines of Python.",
   "puck": {
    "p": "The phrase becomes the seed in three steps: make it lower case with single spaces, run PBKDF2-HMAC-SHA256 with the salt hiu-phrase-v1 and 200,000 rounds, and turn the first 16 bytes (32 for 24 words) into BIP39 words. Verify it, in the web app, has the same steps in a few lines of Python."
   }
  },
  {
   "h": "Use a phrase of your own",
   "p": "The stories are there for ideas. Change any word, or write your own. It only needs to be long enough, and the stories made here are a good measure of that."
  }
 ],
 "why_safe": [
  {
   "h": "Cold wallets that go online",
   "p": "Most “cold” hardware wallets aren’t really cold. To send, you plug them into a phone or computer that is online, and their own app and updates come from the internet. The keys sit on a device that keeps connecting to online ones, and you trust the company’s software, and trust that it hasn’t been updated or modified, with or without your knowledge.",
   "puck": {
    "p": "Most “cold” hardware wallets aren’t really cold. To send, you plug them into a phone or computer that is online. The keys sit on a device that keeps connecting to online ones, and you trust the company’s software, and that nobody has changed it."
   }
  },
  {
   "h": "You trust every update too",
   "p": "That trust has to cover every future version too. An update can change what the device does with your keys, as when a hardware wallet maker shipped an update that could take the keys back out of its devices, after saying that couldn’t be done.",
   "puck": {
    "p": "That trust has to cover every future version too: an update can change what a device does with your keys. Jonemo’s own software is signed, and over Wi-Fi the puck takes only software with that signature."
   }
  },
  {
   "h": "Any old phone is a cold wallet",
   "p": "Here, any old phone or laptop can be the cold wallet. Reset it, connect it to the internet once, open this page, then turn the internet off. From then on it holds your phrase and signs payments without ever going online again.",
   "puck": {
    "h": "The puck is the cold wallet",
    "p": "It makes your phrase, works out your keys and shows your addresses by itself, with no phone or computer. If you join it to your Wi-Fi, that is for new software and for what is on your addresses. The sites it asks see those addresses, never your phrase or your keys. With no Wi-Fi it leaves the amounts out."
   }
  },
  {
   "h": "Payments cross as QR codes",
   "p": "Payments travel between the two devices as QR codes: the online device makes the payment, the offline one checks and signs it, and the online one sends it. The keys never touch a device that is online.",
   "puck": {
    "h": "Payments cross as sound and QR codes",
    "p": "Your phone makes the payment and plays it to the puck as sound. The puck shows what it pays and to whom, signs it when you say so, and shows it as a QR code for the phone to send. The keys never leave the puck.",
    "needs": "mic"
   }
  },
  {
   "h": "Paper is the backup",
   "p": "Done with a payment? Reset the offline device again. Your phrase, written by hand or printed on paper, is the backup, so the device holds no keys at all until the next time you type it in.",
   "puck": {
    "p": "Your phrase, written by hand or printed on paper, is the backup. You can delete the seed from the puck whenever you like, or let it forget the seed at every restart, and type it in again the next time you need it."
   }
  },
  {
   "h": "Open source, checked by anyone",
   "p": "Everything is worked out on this page. The code is open source, and every library is pinned to its exact published version, so anyone can check it.",
   "puck": {
    "p": "Everything is worked out on the puck. The code is open source, and every library is pinned to its exact published version, so anyone can check it."
   }
  }
 ]
};
/* END-SHARED-READING-JSON */
