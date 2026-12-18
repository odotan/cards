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
  // v1.0.108 (app): grown from 42 things in 16 families to 407 things in 125 families. Rules for every word:
  //   - a true rhyme with the rest of its family (checked against a pronouncing dictionary), with a
  //     different sound before the rhyme, so no "ball" with "snowball" or "fish" with "goldfish";
  //   - not a BIP39 word, not a mass word that sounds odd after "a" (no "a jam"), nothing unpleasant;
  //   - no word that sounds like another common word (no "hare"/"hair", "tee"/"tea", "beet"/"beat"),
  //     since a phrase remembered by ear must still be spelled the same way;
  //   - no word with two spellings or an accent (no "barbecue", "latte"), nothing obscure;
  //   - each word in one family only, and no word that is also in the names list.
  // Bigger families are picked more often (a family of n words has n x (n-1) pairs), so every pair of
  // rhyming words is equally likely and each pair carries about 10 bits instead of about 6.
  words.RHYME_FAMILIES = [
    ['avenue', 'screw', 'statue', 'pew', 'horseshoe', 'cuckoo', 'tutu', 'honeydew', 'kazoo'],
    ['nail', 'snail', 'pail', 'trail', 'veil', 'quail', 'ponytail', 'handrail'],
    ['bay', 'ray', 'highway', 'jay'],
    ['queen', 'magazine', 'submarine', 'evergreen', 'canteen', 'ravine', 'trampoline', 'soybean', 'sardine'],
    ['rock', 'block', 'dock', 'peacock', 'frock', 'wok', 'padlock', 'smock'],
    ['lamb', 'clam', 'ram', 'dam', 'tram', 'yam', 'pram'],
    ['rake', 'cupcake', 'snowflake', 'drake', 'brake', 'milkshake', 'rattlesnake'],
    ['telephone', 'drone', 'cone', 'cyclone', 'gemstone', 'trombone', 'scone'],
    ['cartoon', 'balloon', 'lagoon', 'teaspoon', 'cocoon', 'prune', 'baboon', 'bassoon'],
    ['bowl', 'mole', 'casserole', 'keyhole', 'foal', 'flagpole'],
    ['sack', 'backpack', 'shack', 'tack', 'yak', 'lilac', 'racetrack'],
    ['calculator', 'radiator', 'alligator', 'grater'],
    ['bat', 'rat', 'mat', 'vat', 'thermostat', 'bobcat'],
    ['bug', 'mug', 'jug', 'tug', 'pug', 'earplug'],
    ['well', 'bell', 'motel', 'nutshell', 'carousel', 'gazelle'],
    ['pot', 'dot', 'cot'],
    ['hall', 'waterfall', 'snowball', 'shawl', 'mall', 'stall'],
    ['map', 'cap', 'tap', 'strap', 'flap', 'mousetrap'],
    ['pin', 'bin', 'tin', 'chin', 'fin', 'mandolin'],
    ['seal', 'peel', 'eel'],
    ['mill', 'grill', 'quill', 'sill', 'molehill'],
    ['parachute', 'swimsuit', 'newt', 'grapefruit'],
    ['crow', 'rainbow', 'mistletoe'],
    ['bee', 'pea'],
    ['pine', 'spine', 'valentine', 'vine', 'shrine'],
    ['bathroom', 'costume', 'loom', 'plume'],
    ['shore', 'boar', 'oar'],
    ['backyard', 'boulevard', 'postcard'],
    ['jet', 'cassette', 'clarinet', 'baguette'],
    ['hook', 'brook', 'notebook'],
    ['star', 'streetcar', 'crowbar'],
    ['pan', 'caravan', 'sedan', 'snowman', 'flan'],
    ['gear', 'reindeer'],
    ['arcade', 'spade', 'braid', 'lampshade'],
    ['coat', 'moat', 'throat', 'lifeboat'],
    ['tie', 'pie', 'butterfly', 'dragonfly'],
    ['desktop', 'mop', 'lollipop', 'teardrop'],
    ['fairy', 'strawberry', 'prairie', 'canary'],
    ['sub', 'tub', 'cub', 'shrub'],
    ['chick', 'wick', 'toothpick'],
    ['log', 'bulldog'],
    ['pocket', 'socket', 'locket', 'skyrocket'],
    ['quilt', 'kilt', 'stilt'],
    ['shark', 'bark', 'ark', 'lark'],
    ['sheet', 'parakeet'],
    ['bed', 'sled', 'thread', 'bedspread'],
    ['zipper', 'slipper', 'flipper'],
    ['rope', 'slope', 'telescope', 'antelope'],
    ['trout', 'sprout', 'spout', 'snout'],
    ['poster', 'coaster', 'toaster'],
    ['plane', 'chain', 'lane'],
    ['holly', 'trolley', 'dolly', 'collie'],
    ['scoop', 'hoop', 'coop'],
    ['straw', 'paw', 'jigsaw', 'macaw'],
    ['lime', 'dime', 'chime'],
    ['pillow', 'willow', 'armadillo'],
    ['satellite', 'meteorite', 'campsite'],
    ['slate', 'crate', 'paperweight'],
    ['fig', 'wig', 'twig'],
    ['doodle', 'poodle'],
    ['rag', 'handbag', 'stag'],
    ['trunk', 'bunk', 'skunk'],
    ['cloak', 'artichoke'],
    ['plum', 'crumb'],
    ['nickel', 'pickle'],
    ['buck', 'woodchuck'],
    ['cork', 'stork'],
    ['kettle', 'nettle'],
    ['den', 'wren', 'playpen'],
    ['king', 'string', 'sling'],
    ['sparrow', 'wheelbarrow', 'sombrero'],
    ['staircase', 'vase', 'fireplace'],
    ['whistle', 'thistle'],
    ['bank', 'plank'],
    ['dart', 'tart', 'pushcart'],
    ['sink', 'rink', 'mink'],
    ['cutter', 'shutter', 'gutter'],
    ['speaker', 'sneaker'],
    ['tab', 'cab', 'crab'],
    ['rod', 'cod', 'pod'],
    ['playground', 'mound', 'hound'],
    ['dome', 'gnome', 'honeycomb'],
    ['hedge', 'wedge', 'ledge'],
    ['fawn', 'prawn'],
    ['grove', 'cove'],
    ['cello', 'marshmallow'],
    ['crib', 'bib'],
    ['hose', 'primrose'],
    ['vest', 'crest'],
    ['pump', 'stump'],
    ['sheep', 'jeep'],
    ['pit', 'mitt'],
    ['moth', 'tablecloth'],
    ['pearl', 'curl'],
    ['stripe', 'bagpipe'],
    ['chip', 'spaceship'],
    ['spool', 'toadstool'],
    ['shower', 'sunflower'],
    ['band', 'bandstand'],
    ['hatch', 'latch'],
    ['lid', 'squid'],
    ['hut', 'chestnut'],
    ['computer', 'scooter'],
    ['fiddle', 'griddle'],
    ['chimp', 'blimp'],
    ['birch', 'perch'],
    ['hoof', 'sunroof'],
    ['bud', 'spud'],
    ['cuff', 'muff'],
    ['fort', 'passport'],
    ['pike', 'motorbike'],
    ['tile', 'crocodile'],
    ['pup', 'teacup'],
    ['blender', 'fender'],
    ['villa', 'chinchilla'],
    ['steamer', 'streamer'],
    ['cedar', 'feeder'],
    ['hamper', 'camper'],
    ['rover', 'clover'],
    ['bolt', 'colt'],
    ['mustang', 'boomerang'],
    ['handle', 'sandal'],
    ['locker', 'rocker'],
    ['jumper', 'bumper'],
    ['cooler', 'ruler'],
  ];

  // Names that rhyme with things, for a poem that opens on its main character's name:
  //   meet ted  who dreams of a cozy bed
  // [name, 'f' or 'm', the things that rhyme with it]. Every name is from the names list in story.js.
  // v1.0.108 (app): each name takes its whole rhyme family.
  words.NAME_RHYMES = [
    ['Ted', 'm', ['bed', 'sled', 'thread', 'bedspread']],
    ['Jane', 'f', ['plane', 'chain', 'lane']],
    ['Paul', 'm', ['hall', 'waterfall', 'snowball', 'shawl', 'mall', 'stall']],
    ['Sam', 'm', ['lamb', 'clam', 'ram', 'dam', 'tram', 'yam', 'pram']],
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
