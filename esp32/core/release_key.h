#pragma once
/* The public half of the key that signs the puck's versions (tools/sign-key.html makes the pair on Ofir's side; the secret half is never in this project, in a chat or in a log).
   All zeros: no key yet, and the puck takes no version by itself. */
#define RELEASE_KEY { 0 }
