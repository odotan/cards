/* reading_data.h - made by tools/reading_data.mjs from the app's shared/reading.js. Do not edit by hand. */
/* SHA-256 of shared/reading.js: 8c2da44000c3dfc75603a4ff7d85a018eed24e7824d0c4f37c9411998030459c */
#pragma once
typedef struct { const char *p; int needs; } reading_part;            /* needs: what the board must have for it (main/boards.h), 0 for any */
static const reading_part READING_WHY_SAFE[] = {
    { "Your phrase and your keys are made on the device. They leave it only when you ask for a copy.", 0 },
    { "Another device makes a payment and plays it to this one as sound. This one shows what it pays and to whom. It signs only when you hold the button, and shows the signed payment as a QR code for the other device to send.", HAS_MIC },
    { "With Wi-Fi it looks for new software and for what is on your addresses. The sites it asks see those addresses, never your phrase or your keys. Without Wi-Fi it only leaves the amounts out.", 0 },
    { "New software that it finds over Wi-Fi is taken only if it is signed with Jonemo's own key.", 0 },
    { "Write your phrase on paper. The paper is the backup if the device breaks or gets lost.", 0 },
    { "The code is open source, and every library is fixed to one published version, so anyone can check it.", 0 },
};
static const reading_part READING_SEED_WORDS[] = {
    { "Your seed phrase is 12 to 24 words. They are picked at random, or made from your own text, a story or a poem.", 0 },
    { "The words make your seed: 128 characters, 0 to 9 and a to f. A passphrase changes it. A text of your own can make a seed too, without the words. You never have to see it or write it down.", 0 },
    { "The seed makes your private keys. They sign when you send coins.", 0 },
    { "Each private key makes its public key. With that one, anyone can check that you signed.", 0 },
    { "The public keys make your addresses. That's where your coins come in.", 0 },
    { "It only works downwards. Nobody gets from an address to your private keys, or from a key to your seed.", 0 },
    { "The same words always make the same seed, so your paper brings everything back. Change one word, and you get other keys and other addresses.", 0 },
};
#define READING_TITLE_SEED_WORDS "Words, seed, keys"
