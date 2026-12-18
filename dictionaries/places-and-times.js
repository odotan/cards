/* Dictionary: places-and-times.js
   Places, light, times of day, and the little words that place things.
   Part of "Natural language to BIP39 seed phrase". Written for this project.
   Word lists only, no logic. The page code reads them from window.PHRASE_WORDS.
   The lists only shape the random sentences the page suggests. They play no
   part in turning a phrase into a seed, so editing them never changes the seed
   of a phrase you already have. */
(function (words) {
  'use strict';

  // Places in nature take no age and their own opinion words: "a peaceful wide valley", never "a modern
  // lagoon" or "a tidy swamp".
  words.NATURAL_PLACES = [
    'grass', 'sand', 'water', 'ground', 'hill', 'rocks', 'shore', 'peak', 'ridge', 'cliff', 'coast', 'beach',
    'riverbank', 'hillside', 'snow', 'hilltop', 'mountaintop', 'plateau', 'sandbar', 'lakeshore', 'seashore',
    'riverside', 'lakeside', 'haystack', 'stepping stones', 'mountains', 'forest', 'shrubbery', 'hills',
    'meadow', 'lake', 'flowers', 'river', 'peaks', 'dunes', 'field', 'pine trees', 'palm trees', 'cliffs',
    'valleys', 'island', 'marsh', 'swamp', 'cave', 'desert', 'jungle', 'orchard', 'vineyard', 'pond',
    'stream', 'bay', 'clearing', 'canyon', 'glacier', 'reef', 'oasis', 'sunflower field', 'wheat field',
    'meadows', 'vineyards', 'valley', 'woods', 'grove', 'prairie', 'countryside', 'lagoon', 'waterfall',
    'rainforest', 'cove', 'birch woods', 'tulip beds', 'lavender fields', 'cornfields', 'pastures',
    'moorland', 'wetlands', 'foothills', 'highlands', 'lowlands'];

  // Places, split by the preposition that suits them: "on the grass", "in the forest".
  words.SURFACE_PLACES = ['grass', 'sand', 'water', 'path', 'table', 'roof', 'ground', 'wall', 'hill', 'bridge',
    'rocks', 'shore', 'dock', 'pier', 'porch', 'platform', 'square', 'peak',
    'ridge', 'cliff', 'coast', 'beach', 'lawn', 'deck', 'balcony', 'terrace', 'street', 'road', 'stage',
    'riverbank', 'hillside', 'rooftop', 'boardwalk', 'snow',
    'jetty', 'wharf', 'veranda', 'patio', 'staircase', 'hilltop', 'mountaintop', 'plateau', 'sandbar',
    'footbridge', 'drawbridge', 'bandstand', 'gazebo', 'promenade', 'pavement', 'sidewalk', 'doorstep',
    'windowsill', 'rooftop terrace', 'lakeshore', 'seashore', 'seafront', 'waterfront', 'riverside',
    'lakeside', 'haystack', 'stepping stones'];

  words.AREA_PLACES = ['mountains', 'forest', 'shrubbery', 'hills', 'meadow', 'lake', 'garden', 'flowers', 
    'river', 'peaks', 'dunes', 'field', 'pine trees', 'palm trees', 'city skyline', 'castle walls', 'cliffs', 'valleys',
    'village', 'town', 'island', 'marsh', 'swamp', 'cave', 'desert', 'jungle', 'orchard', 'vineyard', 'pond',
    'stream', 'bay', 'park', 'market', 'station', 'kitchen', 'barn', 'mill', 'tower', 'chapel', 'church', 'temple',
    'palace', 'clearing', 'canyon', 'glacier', 'reef', 'oasis', 
    'sunflower field', 'wheat field', 'attic', 'cellar', 'plaza', 'meadows', 'vineyards', 'valley',
    'farmyard', 'courtyard', 'library', 'bakery', 'cafe', 'museum', 'zoo', 'playground',
    'greenhouse', 'lighthouse', 'windmill', 'cottage', 'cabin', 'castle', 'woods', 'grove', 'prairie',
    'countryside', 'lagoon', 'waterfall', 'rose garden', 'ballroom', 'classroom',
    'rainforest', 'cove', 'marina', 'bookshop', 'conservatory', 'observatory', 'planetarium', 'aquarium',
    'farmhouse', 'pantry', 'workshop', 'studio', 'boathouse', 'treehouse', 'chalet', 'lodge', 'inn',
    'pavilion', 'arcade', 'schoolyard', 'churchyard', 'sunroom', 'nursery', 'bandstand', 'toyshop',
    'teahouse', 'bakehouse', 'birch woods', 'tulip beds', 'lavender fields', 'cornfields', 'pastures',
    'moorland', 'wetlands', 'foothills', 'highlands', 'lowlands'];

  // Places that are mass nouns or plurals: "the grass", "near old mountains".
  words.MASS_PLACES = ['grass', 'sand', 'water', 'ground', 'shrubbery', 'snow', 'countryside'];

  // Light, as plain phrases: "in the soft morning light".
  words.LIGHT_NOUNS = ['soft morning light', 'bright midday sun', 'pink evening light', 'cool shade',
    'warm midday glow', 'early light', 'gentle rain', 'snowy air', 'morning mist',
    'twilight glow', 'golden glow', 
    'deep shade', 'evening glow', 'cloudy light', 'rainy light', 'frosty air',
    'foggy air', 
    'soft spring light',
    'haze', 'mist', 'sunshine', 'sunlight', 'moonlight', 'starlight', 'lamplight', 'candlelight',
    'firelight', 'twilight', 'pale moonlight', 'golden haze', 'evening mist', 'amber haze'];

  words.DAYTIMES = ['morning', 'evening', 'day', 'night', 'summer morning', 'summer evening', 'summer night',
    'summer day', 'winter morning', 'winter evening', 'winter night', 'winter day', 'spring morning',
    'spring evening', 'autumn morning', 'autumn evening', 'harvest evening', 'festival day', 'holiday morning',
    'wedding day',
    'afternoon', 'Monday', 'Tuesday', 'Wednesday', 'Thursday', 'Friday', 'Saturday', 'Sunday',
    'Saturday afternoon', 'Sunday afternoon', 'Friday evening', 'Saturday evening', 'Sunday evening',
    'Monday evening', 'Wednesday afternoon', 'Thursday evening', 'Tuesday afternoon'];

  // Times, as whole phrases: "at dusk", "in the small hours".
  words.TIME_PHRASES = [
    'at dawn', 'at dusk', 'at midnight', 'at noon', 'at twilight', 'during the night', 'after lunch',
    'before dawn', 'late in the day', 'first thing in the morning', 'when the sun is low',
    'as the day cools', 'at the first light', 'at the last light', 'at the close of day', 'at daybreak',
    'at sunrise', 'at night', 'at teatime', 'at lunchtime', 'at bedtime', 'at suppertime',
    'after supper', 'after breakfast', 'on Saturday', 'on Sunday afternoon', 'by lunchtime', 'by suppertime',
    'on Friday evening', 'at sundown'];

  // Placements: a fixed phrase, or a preposition and a place, such as "behind the mountains".
  words.PLACEMENT_FIXED = ['in the distance', 'in the background', 'behind them', 'above them', 'far away',
    'close by', 'down below'];

  words.PREPS_PLACE = ['behind', 'beside', 'near', 'above', 'below', 'beyond', 'across from', 'along', 'among',
    'around', 'past', 'over', 'under', 'through'];

  // Background words: how a place is set in front of the scene.
  words.PREPS_BACKGROUND = ['in front of', 'against', 'beside', 'near', 'among', 'above', 'across'];
}(window.PHRASE_WORDS = window.PHRASE_WORDS || {}));
