/* Dictionary: rhymes.js
   Word lists for the rhyming poem: rhyme families, verbs, describing words and line starts.
   Part of "Natural language to BIP39 seed phrase". Written for this project.
   Word lists only, no logic. The page code reads them from window.PHRASE_WORDS.
   The lists only shape the random poems the page suggests. They play no part in
   turning a phrase into a seed, so editing them never changes the seed of a
   phrase you already have. */
(function (words) {
  'use strict';

  // ---- Rhyming poem ----
  // A poem is made of pairs of lines. Both lines of a pair end on a thing from the same rhyme family:
  //   emma paints a happy snail  while her cousin finds a little pail
  // Every word here is plain, easy to spell and written only one way (no "flower bed" or "flowerbed"),
  // and none is a BIP39 word, so a rhyme never uses up the sentence's BIP39 budget. Each family has at
  // least two words, so a pair always has a word for both lines. Each entry takes "a" or "an".
  words.RHYME_FAMILIES = [
    ['cupcake', 'snowflake', 'rake'],
    ['bat', 'mat', 'rat'],
    ['bug', 'mug', 'jug'],
    ['wig', 'twig', 'fig'],
    ['snail', 'pail', 'nail'],
    ['pot', 'dot'],
    ['sled', 'bed'],
    ['bow', 'crow'],
    ['pie', 'tie', 'butterfly'],
    ['coat', 'moat'],
    ['bell', 'well'],
    ['shawl', 'waterfall', 'snowball', 'hall'],
    ['mill', 'quill', 'grill'], // v1.0.82: no rhyme on a word inside a longer word (windmill, teapot, raincoat...)
    ['plane', 'chain', 'lane'],
    ['lamb', 'clam'], // v1.0.74: jam and ham dropped, they sound odd after "a"
    ['trolley', 'holly'],
  ];

  // Names that rhyme with things, for a poem that opens on its main character's name:
  //   meet ted  who dreams of a cozy bed
  // [name, 'f' or 'm', the things that rhyme with it]. Every name is from the names list in story.js.
  words.NAME_RHYMES = [
    ['Ted', 'm', ['bed', 'sled']],
    ['Jane', 'f', ['plane', 'chain', 'lane']],
    ['Paul', 'm', ['shawl', 'waterfall', 'snowball', 'hall']],
    ['Sam', 'm', ['lamb', 'clam']],
    ['Molly', 'f', ['trolley', 'holly']],
  ];

  // How a poem that opens on a name starts: "meet ted", "here comes jane". None holds a BIP39 word.
  words.POEM_INTROS = ['meet', 'here comes', 'look out for', 'hooray for', 'we cheer for', 'a rhyme for',
    'cheers for', 'here is'];

  // What the person in the line does to the thing. Each one suits any thing, animal or place, and is
  // in the present tense for one person: "paints", "dreams of".
  words.POEM_VERBS = ['sees', 'finds', 'draws', 'paints', 'spots', 'loves', 'likes', 'sketches', 'admires',
    'notices', 'remembers', 'dreams of', 'sings of', 'laughs at', 'points at', 'looks at', 'smiles at',
    'waves at', 'thinks of', 'brings home', 'wants', 'shows us', 'hugs', 'picks'];

  // Describing words: a feeling or look, then a colour. Many hold no BIP39 word, so a poem has plenty to
  // pick from once its BIP39 budget is used. None has two spellings (no "cozy" or "cosy"). A thing takes one of them or one of each:
  // "a sleepy snail", "a yellow snail", "a sleepy yellow snail".
  words.POEM_FEELINGS = ['big', 'small', 'little', 'tiny', 'funny', 'shiny', 'lovely', 'pretty', 'old', 'new',
    'sleepy', 'friendly', 'jolly', 'gentle', 'merry', 'busy', 'quiet', 'sunny', 'fancy', 'magic',
    'happy', 'lucky', 'cheerful', 'silly', 'dreamy',
    'sparkly', 'fluffy', 'bouncy', 'fuzzy', 'snowy', 'rosy', 'frosty', 'tidy', 'comfy',
    'toasty', 'twinkly', 'neat']; // v1.0.74: dropped proud, curious, cuddly, giggly, bubbly, wonderful, smiley, perky, grand (odd on things)
  words.POEM_COLORS = ['red', 'blue', 'green', 'yellow', 'pink', 'white', 'golden', 'silver', 'purple',
    'orange', 'brown', 'spotted', 'striped'];

  // How a later first line of a pair starts, before "she" or "he": "at noon she spots a little bug".
  // None of them is "and then".
  words.POEM_STARTS = ['at noon', 'at dawn', 'by night', 'today', 'tonight', 'at last', 'once more', 'next',
    'soon', 'later', 'that day', 'in spring', 'in summer', 'at lunch', 'at home', 'outside', 'by noon',
    'one morning', 'all day', 'once again', 'by the sea', 'at the fair', 'in the rain', 'in the snow',
    'at the park', 'on the way', 'after school', 'in a dream', 'up the hill', 'down the road', 'at bedtime',
    'on Sunday', 'at dusk', 'at teatime', 'at sunrise', 'on Monday', 'on Tuesday', 'on Friday', 'on Saturday',
    'in June', 'in May', 'in July', 'by moonlight', 'at breakfast', 'at supper', 'upstairs', 'downstairs',
    'nearby', 'at playtime', 'on the porch', 'at night', 'at daybreak', 'yesterday', 'in the sunshine'];

  // How the second line of a pair starts, before someone close to the main character.
  words.POEM_JOINERS = ['while', 'as', 'and', 'but', 'so', 'just as', 'and soon', 'and now', 'meanwhile',
    'and later', 'right then', 'till', 'when', 'and next',
    'and so', 'but meanwhile', 'and meanwhile', 'but as', 'and as', 'and yet', 'whereas'];
}(window.PHRASE_WORDS = window.PHRASE_WORDS || {}));
