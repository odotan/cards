/* Dictionary: grammar.js
   Grammar helpers: irregular plurals and nouns that end in s but are singular.
   Part of "Natural language to BIP39 seed phrase". Written for this project.
   Word lists only, no logic. The page code reads them from window.PHRASE_WORDS.
   The lists only shape the random sentences the page suggests. They play no
   part in turning a phrase into a seed, so editing them never changes the seed
   of a phrase you already have. */
(function (words) {
  'use strict';

  // Irregular plurals: only the last word changes.
  words.IRREGULAR_PLURALS = { child: 'children', man: 'men', woman: 'women', mouse: 'mice', sheep: 'sheep', deer: 'deer' };

  // Singular nouns that end in "s", so they are not mistaken for plurals: "an oasis", "a dress".
  words.SINGULAR_S = ['oasis', 'dress', 'grass'];
}(window.PHRASE_WORDS = window.PHRASE_WORDS || {}));
