/* reading_data.h - made by tools/reading_data.mjs from the app's shared/reading.js. Do not edit by hand. */
/* SHA-256 of shared/reading.js: 189102cbe42ee146b68cc5d8394908eb97227914e9cf6f4044393291e9d22d08 */
#pragma once
typedef struct { const char *h, *p; int needs; } reading_page;      /* needs: what the board must have for it (main/boards.h), 0 for any */
static const reading_page READING_PHRASE_OR_SEED[] = {
    { "BIP39 words or a phrase of your own",
      "Almost every wallet uses BIP39: 12 or 24 words from one list of 2,048.", 0 },
    { "BIP39 words or a phrase of your own",
      "Jonemo lets you write a phrase that is anything you want, not just words from that list, and it turns that phrase into the 12 or 24 words for you.", 0 },
    { "The phrase makes the seed, never the other way",
      "The same phrase always gives the same 12 or 24 words, on any device and at any time. You can't go back: the 12 or 24 words never tell anyone your phrase.", 0 },
    { "Why a phrase is better than the seed alone",
      "You choose it, so it can be a sentence you like, a story you edited, or anything long enough. If you lose the 12 or 24 words, type the phrase here again and they come back, for this wallet or any other.", 0 },
    { "Keep both on paper",
      "Write down the phrase and its 12 or 24 words, by hand or printed, and keep them safe. If Jonemo is ever lost or broken, the words still work in any BIP39 wallet.", 0 },
    { "A simple function anyone can rebuild",
      "The phrase becomes the seed in three steps:", 0 },
    { "A simple function anyone can rebuild",
      "make it lower case with single spaces, run PBKDF2-HMAC-SHA256 with the salt hiu-phrase-v1 and 200,000 rounds, and turn the first 16 bytes (32 for 24 words) into BIP39 words.", 0 },
    { "A simple function anyone can rebuild",
      "Verify it, in the web app, has the same steps in a few lines of Python.", 0 },
    { "Use a phrase of your own",
      "The stories are there for ideas. Change any word, or write your own. It only needs to be long enough, and the stories made here are a good measure of that.", 0 },
};
static const reading_page READING_WHY_SAFE[] = {
    { "Cold wallets that go online",
      "Most \"cold\" hardware wallets aren't really cold. To send, you plug them into a phone or computer that is online.", 0 },
    { "Cold wallets that go online",
      "The keys sit on a device that keeps connecting to online ones, and you trust the company's software, and that nobody has changed it.", 0 },
    { "You trust every update too",
      "That trust has to cover every future version too: an update can change what a device does with your keys. Jonemo's own software is signed, and over Wi-Fi it takes only software with that signature.", 0 },
    { "Jonemo is the cold wallet",
      "It makes your phrase, works out your keys and shows your addresses by itself, with no phone or computer. If you join it to your Wi-Fi, that is for new software and for what is on your addresses.", 0 },
    { "Jonemo is the cold wallet",
      "The sites it asks see those addresses, never your phrase or your keys. With no Wi-Fi it leaves the amounts out.", 0 },
    { "Payments cross as sound and QR codes",
      "Your phone makes the payment and plays it to Jonemo as sound. Jonemo shows what it pays and to whom, signs it when you say so, and shows it as a QR code for the phone to send. The keys never leave Jonemo.", HAS_MIC },
    { "Paper is the backup",
      "Your phrase, written by hand or printed on paper, is the backup.", 0 },
    { "Paper is the backup",
      "You can delete the seed from Jonemo whenever you like, or let it forget the seed at every restart, and type it in again the next time you need it.", 0 },
    { "Open source, checked by anyone",
      "Everything is worked out on Jonemo. The code is open source, and every library is pinned to its exact published version, so anyone can check it.", 0 },
};
