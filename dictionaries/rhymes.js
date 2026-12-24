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
  // and (until v1.0.285) none was a BIP39 word. Each family has at
  // least two words, so a pair always has a word for both lines. Each entry takes "a" or "an".
  // v1.0.108 (app): grown from 42 things in 16 families to 407 things in 125 families. Rules for every word:
  //   - a true rhyme with the rest of its family (checked against a pronouncing dictionary), with a
  //     different sound before the rhyme, so no "ball" with "snowball" or "fish" with "goldfish";
  //   - not a BIP39 word, not a mass word that sounds odd after "a" (no "a jam"), nothing unpleasant;
  //   - no word that sounds like another common word (no "hare"/"hair", "tee"/"tea", "beet"/"beat"),
  //     since a phrase remembered by ear must still be spelled the same way;
  //   - no word with two spellings or an accent (no "barbecue", "latte"), nothing obscure;
  //   - no word made of two words put together (no "bedspread", "snowball", "teacup"), and no "kazoo";
  //   - each word in one family only, and no word that is also in the names list.
  // v1.0.175 (app): joined-up words taken out (bedspread, snowball, teacup and the like), and kazoo: 313 things in 106 families.
  // v1.0.285 (app, Ofir): rhymes may now be BIP39 words, since most plain things are (cat, boat, cake). With "Leave out
  //   BIP39 words" on, a poem rhymes only from the others. Grown to 681 things in 196 families, found and checked with
  //   phrase-to-seed-tools/rhymes: WordNet (Princeton) for plain things, the CMU Pronouncing Dictionary for true rhymes
  //   and sound-alikes, and wordfreq to keep to well-known words. The other rules below are unchanged.
  // Bigger families are picked more often (a family of n words has n x (n-1) pairs), so every pair of
  // rhyming words is equally likely and each pair carries about 10 bits instead of about 6.
  words.RHYME_FAMILIES = [
    ['avenue', 'screw', 'statue', 'pew', 'cuckoo', 'tutu', 'kangaroo', 'cashew', 'zoo', 'glue', 'tiramisu'],
    ['nail', 'snail', 'pail', 'trail', 'veil', 'quail', 'scale'],
    ['bay', 'ray', 'jay', 'cafe', 'clay', 'bouquet', 'saute'],
    ['queen', 'magazine', 'submarine', 'canteen', 'ravine', 'trampoline', 'sardine', 'bean', 'screen', 'machine'],
    ['rock', 'block', 'dock', 'wok', 'smock', 'peacock', 'sock'],
    ['lamb', 'clam', 'ram', 'dam', 'tram', 'yam', 'pram', 'ham'],
    ['rake', 'drake', 'brake', 'snake', 'cake', 'lake', 'bake', 'quake'],
    ['telephone', 'drone', 'cone', 'cyclone', 'trombone', 'scone', 'stone'],
    ['cartoon', 'balloon', 'lagoon', 'cocoon', 'prune', 'baboon', 'bassoon', 'spoon', 'dune', 'moon'],
    ['bowl', 'mole', 'casserole', 'foal', 'goal', 'scroll'],
    ['sack', 'shack', 'tack', 'yak', 'lilac', 'snack', 'track', 'jack'],
    ['calculator', 'radiator', 'alligator', 'grater', 'elevator', 'incinerator'],
    ['bat', 'rat', 'mat', 'vat', 'thermostat', 'hat', 'flat'], ['bug', 'mug', 'jug', 'tug', 'pug', 'rug', 'plug'],
    ['well', 'bell', 'motel', 'carousel', 'gazelle', 'shell', 'citadel', 'lapel'], ['pot', 'dot', 'cot', 'yacht'],
    ['hall', 'shawl', 'mall', 'stall', 'wall', 'ball'], ['map', 'cap', 'tap', 'strap', 'flap'],
    ['pin', 'bin', 'tin', 'chin', 'fin', 'mandolin', 'twin'], ['seal', 'peel', 'eel', 'wheel', 'meal', 'keel'],
    ['mill', 'grill', 'quill', 'sill', 'daffodil', 'hill', 'pill'],
    ['parachute', 'newt', 'flute', 'boot', 'fruit', 'suit'],
    ['crow', 'mistletoe', 'rhino', 'buffalo', 'radio', 'banjo', 'meadow', 'indigo', 'calico', 'gizmo'],
    ['bee', 'pea', 'pony', 'tree', 'ski'], ['pine', 'spine', 'valentine', 'vine', 'shrine', 'sign', 'twine'],
    ['costume', 'loom', 'plume', 'broom'],
    ['shore', 'boar', 'oar', 'drawer', 'door', 'floor', 'dinosaur', 'sycamore', 'centaur'],
    ['jet', 'cassette', 'clarinet', 'baguette', 'pet'], ['hook', 'brook', 'book', 'cook', 'nook'],
    ['pan', 'caravan', 'sedan', 'flan', 'fan', 'catamaran'],
    ['arcade', 'spade', 'braid', 'lemonade', 'blade', 'shade', 'jade'],
    ['coat', 'moat', 'throat', 'goat', 'note', 'boat', 'float', 'oat'], ['tie', 'pie', 'fly'], ['mop', 'lollipop'],
    ['fairy', 'prairie', 'canary', 'cherry', 'raspberry', 'monastery'],
    ['sub', 'tub', 'cub', 'shrub', 'club', 'hub'], ['chick', 'wick', 'stick', 'brick'],
    ['pocket', 'socket', 'locket', 'rocket'], ['quilt', 'kilt', 'stilt'], ['shark', 'bark', 'ark', 'lark', 'park'],
    ['sheet', 'parakeet', 'seat', 'treat'], ['bed', 'sled', 'thread', 'shed'], ['zipper', 'slipper', 'flipper'],
    ['rope', 'slope', 'telescope', 'antelope', 'soap'], ['trout', 'sprout', 'spout', 'snout'],
    ['poster', 'coaster', 'toaster'], ['plane', 'chain', 'lane', 'crane', 'cane'],
    ['holly', 'trolley', 'dolly', 'collie'], ['scoop', 'hoop', 'coop', 'soup', 'loop'],
    ['straw', 'paw', 'macaw', 'saw', 'claw'], ['lime', 'dime', 'chime'], ['pillow', 'willow', 'armadillo'],
    ['satellite', 'meteorite', 'kite', 'bite'], ['slate', 'crate', 'gate', 'skate'],
    ['fig', 'wig', 'twig', 'pig', 'jig'], ['doodle', 'poodle', 'noodle'], ['rag', 'stag', 'bag', 'flag'],
    ['trunk', 'bunk', 'skunk'], ['cloak', 'artichoke', 'oak'], ['plum', 'crumb'], ['nickel', 'pickle'],
    ['cork', 'stork', 'fork'], ['kettle', 'nettle'], ['den', 'wren', 'hen', 'pen', 'glen'],
    ['king', 'string', 'sling', 'swing'], ['sparrow', 'sombrero'], ['whistle', 'thistle'],
    ['bank', 'plank', 'tank'], ['dart', 'tart', 'cart'], ['sink', 'rink', 'mink', 'pink'],
    ['cutter', 'shutter', 'gutter', 'butter'], ['speaker', 'sneaker', 'beaker'], ['tab', 'cab', 'crab', 'slab'],
    ['rod', 'cod', 'pod'], ['mound', 'hound'], ['dome', 'gnome', 'comb', 'velodrome'], ['hedge', 'wedge', 'ledge'],
    ['fawn', 'prawn', 'dawn', 'lawn'], ['grove', 'cove', 'stove', 'clove'], ['crib', 'bib'],
    ['vest', 'crest', 'chest', 'nest'], ['pump', 'stump', 'bump'], ['sheep', 'jeep'], ['pit', 'mitt', 'kit'],
    ['pearl', 'curl'], ['hatch', 'latch', 'match', 'patch', 'thatch'], ['lid', 'squid'], ['computer', 'scooter'],
    ['fiddle', 'griddle'], ['chimp', 'blimp'], ['birch', 'perch', 'church'], ['bud', 'spud'], ['cuff', 'muff'],
    ['tile', 'crocodile'], ['blender', 'fender'], ['villa', 'chinchilla', 'vanilla'],
    ['steamer', 'streamer', 'lemur'], ['cedar', 'feeder'], ['hamper', 'camper'], ['rover', 'clover'],
    ['bolt', 'colt'], ['mustang', 'boomerang', 'fang'], ['handle', 'sandal', 'candle'], ['locker', 'rocker'],
    ['jumper', 'bumper'], ['cooler', 'ruler'], ['dog', 'log'], ['fox', 'box'], ['moose', 'goose', 'caboose'],
    ['duck', 'puck', 'truck'], ['parrot', 'ferret'], ['eagle', 'beagle'], ['flamingo', 'dingo'],
    ['mouse', 'blouse', 'house'], ['bunny', 'money'], ['weasel', 'easel'], ['possum', 'blossom'],
    ['mule', 'stool', 'school', 'pool'], ['giraffe', 'calf'], ['jaguar', 'jar', 'guitar', 'car', 'bar'],
    ['panda', 'veranda'], ['kitten', 'mitten'], ['puppy', 'guppy'], ['toad', 'road'], ['fish', 'dish', 'wish'],
    ['pike', 'bike'], ['spider', 'slider'], ['apple', 'chapel'], ['peach', 'beach'],
    ['grape', 'cape', 'shape', 'tape'], ['coconut', 'hut'], ['corn', 'horn', 'thorn'],
    ['cheese', 'breeze', 'trapeze'], ['toast', 'coast'], ['egg', 'leg', 'peg', 'keg'], ['rice', 'slice', 'spice'],
    ['glass', 'grass'], ['ladle', 'cradle'], ['chair', 'square', 'mare', 'snare'], ['bench', 'wrench'],
    ['couch', 'pouch'], ['table', 'cable', 'gable', 'sable'], ['lamp', 'stamp', 'camp', 'ramp'], ['frame', 'game'],
    ['porch', 'torch'], ['barn', 'yarn'], ['castle', 'tassel'], ['tower', 'shower', 'cauliflower'],
    ['knob', 'cob', 'kebab'], ['ribbon', 'gibbon'], ['buckle', 'honeysuckle'], ['brush', 'plush'], ['harp', 'tarp'],
    ['gong', 'song'], ['page', 'stage', 'cage'], ['globe', 'robe'], ['letter', 'sweater'], ['pencil', 'stencil'],
    ['crayon', 'pylon'], ['racket', 'jacket'], ['hood', 'wood'], ['shirt', 'skirt'], ['dress', 'chess'],
    ['gown', 'crown', 'clown', 'town'], ['mask', 'flask', 'cask'], ['leaf', 'reef'],
    ['seed', 'bead', 'tweed', 'steed', 'centipede'], ['rose', 'hose'], ['ash', 'sash'], ['maple', 'staple'],
    ['mountain', 'fountain'], ['valley', 'alley', 'galley'], ['field', 'shield'], ['cave', 'wave'],
    ['sand', 'hand', 'stand'], ['river', 'sliver'], ['creek', 'teak'], ['pond', 'wand'],
    ['ship', 'drip', 'clip', 'chip'], ['wagon', 'dragon'], ['trailer', 'sailor'], ['farm', 'arm', 'alarm', 'charm'],
    ['station', 'duplication', 'inhalation', 'dalmatian'], ['path', 'bath'], ['gift', 'thrift'],
    ['spear', 'gear', 'chandelier'], ['toy', 'soy'], ['pipe', 'stripe'], ['casino', 'cappuccino'],
    ['booth', 'tooth'], ['hull', 'gull'], ['soda', 'pagoda'], ['lace', 'brace'], ['foil', 'coil', 'gargoyle'],
    ['saddle', 'paddle'], ['tavern', 'cavern'],
  ];

  // Names that rhyme with things, for a poem that opens on its main character's name:
  //   meet ted  who dreams of a cozy bed
  // [name, 'f' or 'm', the things that rhyme with it]. Every name is from the names list in story.js.
  // v1.0.108 (app): each name takes its whole rhyme family.
  words.NAME_RHYMES = [
    ['Ted', 'm', ['bed', 'sled', 'thread', 'shed']],
    ['Jane', 'f', ['plane', 'chain', 'lane', 'crane', 'cane']],
    ['Paul', 'm', ['hall', 'shawl', 'mall', 'stall', 'wall', 'ball']],
    ['Sam', 'm', ['lamb', 'clam', 'ram', 'dam', 'tram', 'yam', 'pram', 'ham']],
  ];

  // How a poem that opens on a name starts: "meet ted", "here comes jane". None holds a BIP39 word.
  words.POEM_INTROS = ['meet', 'here comes', 'look out for', 'hooray for', 'we cheer for', 'a rhyme for',
    'cheers for', 'here is'];

  // What the person in the line does to the thing. Each one suits any thing, animal or place, and is
  // in the present tense for one person: "paints", "dreams of".
  words.POEM_VERBS = ['sees', 'finds', 'draws', 'paints', 'spots', 'loves', 'likes', 'sketches', 'admires',
    'notices', 'remembers', 'dreams of', 'sings of', 'laughs at', 'points at', 'looks at', 'smiles at',
    'waves at', 'thinks of', 'brings home', 'wants', 'shows us', 'hugs', 'picks',
    // v1.0.285: more (Ofir, grow the dictionary)
    'talks about', 'writes about', 'reads about', 'hears about', 'asks about', 'waits for', 'looks for', 'searches for', 'hopes for', 'wishes for', 'cheers for', 'whispers about', 'jokes about', 'learns about', 'imagines', 'describes', 'praises', 'greets', 'visits', 'watches', 'meets', 'names', 'counts', 'discovers', 'pictures', 'follows'];

  // Describing words: a feeling or look, then a colour. Many hold no BIP39 word, so a poem has plenty to
  // pick from once its BIP39 budget is used. None has two spellings (no "cozy" or "cosy"). A thing takes one of them or one of each:
  // "a sleepy snail", "a yellow snail", "a sleepy yellow snail".
  words.POEM_FEELINGS = ['big', 'small', 'little', 'tiny', 'funny', 'shiny', 'lovely', 'pretty', 'old', 'new',
    'sleepy', 'friendly', 'jolly', 'gentle', 'merry', 'busy', 'quiet', 'sunny', 'fancy', 'magic',
    'happy', 'lucky', 'cheerful', 'silly', 'dreamy',
    'sparkly', 'fluffy', 'bouncy', 'fuzzy', 'snowy', 'rosy', 'frosty', 'tidy', 'comfy',
    'toasty', 'twinkly', 'neat',
    // v1.0.285: more (Ofir, grow the dictionary)
    'bright', 'soft', 'warm', 'cool', 'round', 'smooth', 'fresh', 'clean', 'calm', 'sweet', 'kind', 'brave', 'wild', 'glossy', 'tall', 'long', 'wide', 'dainty', 'sturdy', 'wobbly', 'squeaky', 'glowing', 'glittery', 'misty', 'breezy', 'lazy', 'chirpy', 'peppy', 'zippy', 'jumpy', 'wiggly', 'giant', 'mighty', 'noble', 'royal', 'humble', 'cute', 'fine', 'fair', 'rare', 'clever', 'quick', 'slow', 'nimble', 'playful', 'starry', 'rainy', 'cloudy', 'windy', 'icy', 'chilly', 'snug', 'curly', 'wavy', 'bumpy', 'shaggy', 'huge', 'lively', 'sleek', 'polished', 'painted', 'patient', 'faithful', 'loyal', 'hungry', 'chatty', 'bashful', 'shy', 'tender', 'cheeky', 'daring', 'dashing', 'jazzy', 'snazzy', 'nifty', 'groovy', 'swift', 'eager', 'careful']; // v1.0.74: dropped proud, curious, cuddly, giggly, bubbly, wonderful, smiley, perky, grand (odd on things)
  words.POEM_COLORS = ['red', 'blue', 'green', 'yellow', 'pink', 'white', 'golden', 'silver', 'purple',
    'orange', 'brown', 'spotted', 'striped'];

  // How a later first line of a pair starts, before "she" or "he": "at noon she spots a little bug".
  // None of them is "and then", and none is two words joined into one (no "bedtime", "upstairs").
  words.POEM_STARTS = ['at noon', 'at dawn', 'by night', 'today', 'tonight', 'at last', 'once more', 'next',
    'soon', 'later', 'that day', 'in spring', 'in summer', 'at lunch', 'at home', 'by noon',
    'one morning', 'all day', 'once again', 'by the sea', 'at the fair', 'in the rain', 'in the snow',
    'at the park', 'on the way', 'after school', 'in a dream', 'up the hill', 'down the road',
    'on Sunday', 'at dusk', 'on Monday', 'on Tuesday', 'on Friday', 'on Saturday',
    'in June', 'in May', 'in July', 'at supper',
    'on the porch', 'at night', 'yesterday',
    // v1.0.285: more (Ofir, grow the dictionary)
    'on Thursday', 'on Wednesday', 'in April', 'in March', 'in August', 'in October', 'in winter', 'in autumn', 'after lunch', 'before bed', 'after dinner', 'at the beach', 'at the zoo', 'in the garden', 'in the woods', 'by the lake', 'by the river', 'on the bus', 'on the train', 'at the shop', 'at the library', 'in the kitchen', 'on the stairs', 'by the window', 'under the stars', 'in the morning', 'in the evening', 'last night', 'last week', 'this morning', 'this evening', 'one day', 'one night', 'every day'];

  // How the second line of a pair starts, before someone close to the main character.
  words.POEM_JOINERS = ['while', 'as', 'and', 'but', 'so', 'just as', 'and soon', 'and now',
    'and later', 'right then', 'till', 'when', 'and next',
    'and so', 'but as', 'and as', 'and yet'];
}(window.PHRASE_WORDS = window.PHRASE_WORDS || {}));
