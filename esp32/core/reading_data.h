/* reading_data.h - made by tools/reading_data.mjs from the app's shared/reading.js. Do not edit by hand. */
/* SHA-256 of shared/reading.js: eb36e52a60ea1b17b4b3ff0f74994f07fb3cb5034529ae778550869105bd8585 */
#pragma once
typedef struct { const char *p; int needs; } reading_part;            /* needs: what the board must have for it (main/boards.h), 0 for any */
static const reading_part READING_WHY_SAFE[] = {
    { "The seed stays on the puck", 0 },
    { "It signs only while you hold", 0 },
    { "Updates need Jonemo's own key", 0 },
    { "Anyone can check the code", 0 },
};
