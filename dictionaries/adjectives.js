/* Dictionary: adjectives.js
   Adjectives: general groups, and the ones that fit people, animals, places, times of day and objects.
   Part of "Natural language to BIP39 seed phrase". Written for this project.
   Word lists only, no logic. The page code reads them from window.PHRASE_WORDS.
   The lists only shape the random sentences the page suggests. They play no
   part in turning a phrase into a seed, so editing them never changes the seed
   of a phrase you already have. */
(function (words) {
  'use strict';

  // The eight adjective groups, in English order. Each group holds words that only describe in that way.
  words.OPINION = ['lovely', 'beautiful', 'charming', 'cheerful', 'clever', 'gentle',
    'brave', 'friendly', 'kind', 'proud', 'pleasant', 'grand', 'fancy', 'humble', 'plain',
    'elegant', 'graceful', 'mysterious', 'peaceful', 'joyful', 'wise', 
    'nice', 'gorgeous', 'dreamy', 'cute', 'handsome', 'tidy', 'neat'];

  words.SIZE = ['tiny', 'small', 'little', 'large', 'big', 'huge', 'giant', 'tall', 'short', 'narrow', 'wide',
    'long', 'deep', 'shallow', 'slim', 'massive', 'compact', 'broad', 'enormous', 'vast'];

  words.AGE = ['old', 'young', 'ancient', 'modern', 'antique', 'vintage', 'aged', 'mature',
    'brand new', 'fresh', 'classic', 'timeless'];

  words.SHAPE = ['round', 'flat', 'curved', 'oval', 'pointed', 'spiral',
    'domed', 'hooked', 'arched', 'tapered', 'wavy', 'rounded',
    'angular', 'coiled'];

  // Origin: where a thing comes from, without naming any country, nation or people.
  words.ORIGIN = ['imported', 'local', 'factory', 'mountain', 
    'tropical', 'urban', 'rural', 'farm', 'coastal', 'studio',
    
    'northern', 'southern', 'eastern', 'western'];

  words.PURPOSE = ['dining', 'sleeping', 'cooking', 'reading', 'walking', 'sailing', 'fishing', 'gardening',
    'hiking', 'swimming', 'writing', 'dancing', 'camping', 'working', 'wedding',
    'sporting', 'school', 'party', 'picnic', 'drawing', 'bathing', 'reception', 'rowing', 'climbing',
    'sewing', 'cleaning', 'serving'];

  // Colours and materials, in the same groups as above. Only plain, everyday colour words: no navy,
  // scarlet, ivory and the like.
  words.COLORS = ['red', 'yellow', 'blue', 'green', 'white', 'black', 'orange', 'purple', 'pink', 'brown'];

  words.MATERIALS = ['wooden', 'silk', 'cotton', 'leather', 'glass', 'metal', 'striped', 'spotted',
    'floral', 'velvet', 'denim', 'plastic', 'ceramic', 'marble', 'stone', 'paper', 'rubber',
    'bamboo', 'straw', 'linen', 'satin', 'lace', 'fur', 'felt', 'iron', 'steel', 'brass',
    'tin', 'clay', 'wool', 'quilted', 'printed', 'dotted', 'plaid', 
    'canvas', 'nylon', 'mesh', 'pearl', 'crystal',
    'carved', 'woven', 'waxed', 'frosted'];

  // Which groups suit each kind of noun, in English order, and within each group only the words
  // that suit that kind. A person is never "factory", "striped", "vast" or "brand new", a meadow is
  // never "spiral", "reading" or "brave", and a morning is never "tidy". An object takes opinion, size,
  // age and colour only, from words that suit a thing: "a lovely big old red kite", never "a young
  // fridge", "a brave banner" or "a spiral fishing violin". Clothes take every group and every word.
  words.PERSON_OPINION = ['lovely', 'beautiful', 'charming', 'cheerful', 'clever', 'gentle', 'brave',
    'friendly', 'kind', 'proud', 'pleasant', 'elegant', 'graceful', 'joyful', 'wise', 'nice', 'gorgeous',
    'cute', 'handsome', 'humble', 'peaceful', 'mysterious'];

  words.ANIMAL_OPINION = ['lovely', 'beautiful', 'charming', 'cheerful', 'clever', 'gentle', 'brave',
    'friendly', 'proud', 'graceful', 'joyful', 'wise', 'nice', 'gorgeous', 'cute', 'handsome', 'peaceful',
    'mysterious'];

  words.PLACE_OPINION = ['lovely', 'beautiful', 'charming', 'cheerful', 'pleasant', 'grand', 'fancy',
    'humble', 'plain', 'elegant', 'mysterious', 'peaceful', 'nice', 'gorgeous', 'dreamy', 'cute', 'tidy', 'neat'];

  words.DAYTIME_OPINION = ['lovely', 'beautiful', 'cheerful', 'pleasant', 'peaceful', 'nice', 'dreamy',
    'joyful', 'sunny', 'quiet', 'busy', 'happy',
    'glorious', 'splendid', 'delightful', 'mellow', 'breezy', 'balmy'];

  // No word about a person's body that could hurt, such as "short" or "slim".
  words.PERSON_SIZE = ['tiny', 'small', 'little', 'big', 'tall', 'strong', 'sporty'];

  // No word that could read as an insult, such as "chubby".
  words.ANIMAL_SIZE = [
    'tiny', 'small', 'little', 'large', 'big', 'huge', 'giant', 'playful', 'fluffy', 'enormous', 'sleek',
    'speedy', 'sleepy'];

  words.PLACE_SIZE = [
    'tiny', 'small', 'little', 'large', 'big', 'huge', 'giant', 'narrow', 'wide', 'long', 'massive',
    'compact', 'broad', 'enormous', 'vast', 'sprawling', 'sweeping'];

  words.LIVING_AGE = ['old', 'young'];

  words.PLACE_AGE = ['old', 'ancient', 'modern', 'classic', 'timeless', 'brand new',
    'historic', 'weathered', 'newly built'];

  words.ANIMAL_COLORS = ['brown', 'black', 'white', 'orange'];

  words.NATURE_OPINION = ['lovely', 'beautiful', 'charming', 'pleasant', 'peaceful', 'nice', 'gorgeous', 'dreamy',
    'mysterious', 'quiet', 'sunny', 'misty', 'shady', 'sunlit', 'breezy', 'scenic', 'wild', 'glorious', 'calm',
    'green', 'golden'];

  words.OBJECT_OPINION = ['lovely', 'beautiful', 'charming', 'fancy', 'plain', 'elegant', 'nice', 'gorgeous',
    'cute', 'neat', 'pretty', 'shiny', 'special', 'handy', 'stylish', 'dainty', 'splendid', 'marvelous', 'delightful', 'sturdy', 'trusty', 'sparkly',
    'polished', 'precious', 'treasured', 'cherished', 'adorable'];

  words.OBJECT_SIZE = [
    'tiny', 'small', 'little', 'large', 'big', 'huge', 'giant', 'heavy', 'light', 'enormous', 'massive',
    'compact', 'mini', 'oversized', 'hefty', 'pocket-sized'];

  words.OBJECT_AGE = ['old', 'new', 'antique', 'vintage', 'brand new', 'modern', 'classic',
    'retro', 'weathered', 'timeless', 'handmade', 'homemade', 'newly made', 'freshly painted'];
}(window.PHRASE_WORDS = window.PHRASE_WORDS || {}));
