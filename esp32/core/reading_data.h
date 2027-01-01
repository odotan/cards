/* reading_data.h - made by tools/reading_data.mjs from the app's shared/reading.js. Do not edit by hand. */
/* SHA-256 of shared/reading.js: 630b8b1f135d755c19db3d60c7d8d38f05abc810422c6e772305fc447273c2c5 */
#pragma once
#include <stdbool.h>
typedef struct { const char *p; int needs; bool lead; } reading_part; /* needs: what the board must have for it (main/boards.h), 0 for any; lead: in larger letters, only the first */
static const reading_part READING_WHY_SAFE[] = {
    { "Your phrase and your keys are made on the device. They leave it only when you ask for a copy.", 0, false },
    { "Another device makes a payment and plays it to this one as sound. This one shows what it pays and to whom. It signs only when you hold the button, and shows the signed payment as a QR code for the other device to send.", HAS_MIC, false },
    { "With Wi-Fi it looks for new software and for what is on your addresses. The sites it asks see those addresses, never your phrase or your keys. Without Wi-Fi it only leaves the amounts out.", 0, false },
    { "New software that it finds over Wi-Fi is taken only if it is signed with Jonemo's own key.", 0, false },
    { "Write your phrase on paper. The paper is the backup if the device breaks or gets lost.", 0, false },
    { "The code is open source, and every library is fixed to one published version, so anyone can check it.", 0, false },
};
static const reading_part READING_SEED_WORDS[] = {
    { "Your words are\nyour \"seed phrase\".\nThe seed phrase is turned into your seed, a string of 128 characters.\nThe seed makes your private keys, which let you send coins.\nEach private key makes its public address, which lets you receive coins.\nAny mistake or change in your words changes everything.", 0, true },
    { "Standard seed phrases are 12 to 24 random words. Jonemo can also make them from your own text, or from a story or a poem that it generates for you.", 0, false },
    { "You can add a passphrase, so found words alone aren't enough.", 0, false },
    { "It only goes one way. Nobody can get from your public address to your private key, or from a key to your seed.", 0, false },
    { "The same words always make the same seed. A copy of your words on paper is the best backup of your coins.", 0, false },
};
static const reading_part READING_ONLINE[] = {
    { "Online is easier.", 0, true },
    { "Online, this device shows your amounts, makes a payment, signs it and sends it, all by itself.", 0, false },
    { "The risk: your private keys are on a device that is on the internet. Through a fault in the software, somebody far away could get at them.", 0, false },
};
static const reading_part READING_OFFLINE[] = {
    { "Offline is safer.", 0, true },
    { "Offline, this device never joins a Wi-Fi. Another one, a phone or a computer, goes online for it.", 0, false },
    { "That one only ever gets your watch key. With it, it sees your coins and prepares a payment, but it can't spend anything.", 0, false },
    { "This device shows you the payment and signs it once you agree. Your words and your private keys never leave it.", 0, false },
    { "To update an offline device: reset it, go online, update, and reset it again. Then enter your words from your paper.", 0, false },
    { "You can go online later, in Settings. To be offline again after that, reset the device and make a new seed phrase. The old one was online.", 0, false },
};
