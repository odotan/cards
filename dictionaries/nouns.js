/* Dictionary: nouns.js
   Nouns: people, animals, objects, clothes, how many, and poses.
   Part of "Natural language to BIP39 seed phrase". Written for this project.
   Word lists only, no logic. The page code reads them from window.PHRASE_WORDS.
   The lists only shape the random sentences the page suggests. They play no
   part in turning a phrase into a seed, so editing them never changes the seed
   of a phrase you already have. */
(function (words) {
  'use strict';

  // People, animals and things that can be a subject, or be held or placed in the scene.
  words.PEOPLE = ['girl', 'boy', 'father', 'mother', 'woman', 'man',
    'chef', 'farmer', 'dancer', 'baby', 'child', 'painter', 'sailor', 'gardener',
    'baker', 'musician', 'teacher', 'nurse', 'scout', 'princess', 'king', 'queen', 'wizard', 'knight',
    'grandmother', 'grandfather', 'aunt', 'uncle', 'sister', 'brother', 'student', 'doctor', 'pilot',
    'artist', 'singer', 'poet', 'writer', 'captain', 'shepherd', 'prince', 'bride', 'groom', 'clown',
    'juggler', 'skater', 'surfer', 'hiker', 'friend', 'builder', 'tailor',
    'ranger', 'explorer', 'astronaut', 'firefighter', 'librarian', 'drummer'];

  words.ANIMALS = ['dog', 'horse', 'cat', 'fox', 'owl', 'deer', 'rabbit', 'goat', 'pony', 'duck', 'swan', 'lamb',
    'puppy', 'kitten', 'bear', 'cow', 'parrot', 'dolphin', 'turtle', 'eagle', 'lion', 'bird',
    'sheep', 'penguin', 'hen', 'chicken', 'rooster', 'pig', 'donkey', 'camel', 'zebra', 'giraffe',
    'elephant', 'monkey', 'panda', 'koala', 'squirrel', 'hedgehog', 'otter', 'beaver', 'frog', 'butterfly',
    'robin', 'peacock', 'flamingo', 'whale', 'tiger', 'kangaroo', 'hamster', 'raccoon', 'llama',
    'puffin', 'toucan', 'heron', 'stork', 'sparrow', 'finch', 'duckling', 'walrus', 'seal',
    'porcupine', 'chipmunk', 'badger', 'moose', 'reindeer', 'bison', 'alpaca', 'ram', 'gerbil', 'ferret',
    'crab', 'starfish', 'seahorse', 'ladybug', 'bumblebee', 'firefly', 'caterpillar', 'snail', 'chameleon',
    'meerkat', 'lemur', 'sloth', 'hippo', 'rhino', 'cheetah', 'koala bear', 'grizzly bear', 'cockatoo',
    'parakeet', 'canary', 'goldfish', 'kingfisher', 'woodpecker', 'magpie'];

  words.OBJECTS = ['lantern', 'boat', 'kite', 'bicycle', 'umbrella', 'balloon', 'cart', 'bench', 'lamp',
    'basket', 'ladder', 'guitar', 'mirror', 'chair', 'bell', 'flag', 'bag', 'hat', 'suitcase', 'vase',
    'book', 'ball', 'kettle', 'drum', 'trumpet', 'violin', 'piano', 'camera', 'globe', 'compass',
    'anchor', 'paddle', 'oar', 'barrel', 'bucket', 'shovel', 'rake', 'hammer', 'sled',
    'scooter', 'tricycle', 'canoe', 'tent', 'blanket', 'pillow',
    'cushion', 'rug', 'curtain', 'cabinet', 'drawer', 'stool', 'sofa', 'armchair', 'fridge', 'oven', 'toaster',
    'clock', 'radio', 'phone', 'pot', 'pan', 'bowl', 'plate', 'jug', 'jar', 'bottle', 'mug', 'spoon', 'flute',
    'harp', 'sail', 'banner', 'candle', 'wreath', 'frame', 'sign', 'gate',
    'cage', 'swing', 'wagon', 'briefcase', 'purse', 'wallet',
    'key', 'map', 'ticket', 'letter', 'envelope', 'pencil', 'ribbon', 'feather',
    'shell', 'statue', 'fountain', 'treasure chest', 'rocking horse',
    'teapot', 'saucepan', 'ladle', 'whisk', 'rolling pin', 'teacup', 'saucer', 'lampshade', 'birdcage',
    'hammock', 'wheelbarrow', 'flowerpot', 'teddy bear', 'puppet', 'yo-yo', 'telescope', 'backpack',
    'lunchbox', 'thermos', 'notebook', 'sketchbook', 'paintbrush', 'easel', 'crayon', 'ukulele', 'accordion',
    'xylophone', 'tambourine', 'banjo', 'cello', 'trombone', 'harmonica', 'hourglass', 'birdhouse',
    'mailbox', 'doormat', 'footstool', 'bookshelf', 'bookcase', 'dresser', 'wardrobe', 'nightstand', 'quilt',
    'stroller', 'skateboard', 'surfboard', 'unicycle', 'sailboat', 'rowboat', 'kayak', 'pinwheel', 'scarf',
    'mitten', 'tablecloth', 'gingerbread house', 'sunflower', 'bouquet', 'wind chime'];

  words.CLOTHES = ['dress', 'shirt', 'coat', 'hat', 'scarf', 'jacket', 'skirt', 'sweater', 'apron', 'boots', 'hood',
    'gown', 'overalls', 'cape', 'blouse', 'vest', 'robe', 'cloak', 
    'shawl', 'gloves', 'mittens', 'socks', 'shoes', 'sandals', 'slippers', 'belt', 'cap', 'beanie',
    'helmet', 'mask', 'crown', 'veil', 'pants', 'shorts', 'jeans', 'suit', 'uniform'];

  // How many of a group: a number, or a word for a group.
  // Group words suit their kind: "a crowd of" people, "a family of" animals, "a row of" things.
  words.QUANTITIES_BASE = ['two', 'three', 'four', 'five', 'six', 'seven', 'eight', 'nine', 'ten', 'a dozen',
    'a pair of', 'several', 'many', 'a few'];

  // Animals and things get only the poses that suit them: a dog can run, a lantern cannot laugh.
  words.ANIMAL_POSES = ['standing', 'sitting', 'running', 'walking', 'playing', 'looking up', 'resting', 'jumping'];

  words.OBJECT_POSES = ['standing', 'sitting', 'leaning', 'resting', 'hanging', 'shining'];
}(window.PHRASE_WORDS = window.PHRASE_WORDS || {}));
