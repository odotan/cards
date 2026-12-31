/* reading_data.h - made by tools/reading_data.mjs from the app's shared/reading.js. Do not edit by hand. */
/* SHA-256 of shared/reading.js: abaac19d1bbc095ade6369155c2f61f9befe50e574d3e7c10be479e03d8febf4 */
#pragma once
typedef struct { const char *p; int needs; } reading_part;            /* needs: what the board must have for it (main/boards.h), 0 for any */
static const reading_part READING_WHY_SAFE[] = {
    { "Your phrase and your keys are made on the device. They leave it only when you ask for a copy.", 0 },
    { "Your phone makes a payment and plays it to the device as sound. The device shows what it pays and to whom. It signs only when you hold the button, and shows the signed payment as a QR code for your phone to send.", HAS_MIC },
    { "With Wi-Fi it looks for new software and for what is on your addresses. The sites it asks see those addresses, never your phrase or your keys. Without Wi-Fi it only leaves the amounts out.", 0 },
    { "New software that it finds over Wi-Fi is taken only if it is signed with Jonemo's own key.", 0 },
    { "Write your phrase on paper. The paper is the backup if the device breaks or gets lost.", 0 },
    { "The code is open source, and every library is fixed to one published version, so anyone can check it.", 0 },
};
