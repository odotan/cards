/* Dictionary: endings.js
   Sentence endings: the outro frame (joiner, thing, verb, manner, where) and older closers.
   Part of "Natural language to BIP39 seed phrase". Written for this project.
   Word lists only, no logic. The page code reads them from window.PHRASE_WORDS.
   The lists only shape the random sentences the page suggests. They play no
   part in turning a phrase into a seed, so editing them never changes the seed
   of a phrase you already have. */
(function (words) {
  'use strict';

  // The closer: the last words of the sentence, so it always ends on a full picture.
  // The closing frame: [joining word] [a thing in nature or town] [a verb that suits it] [how] [where].
  // Each thing has its own verbs, so the sun sets and the bells ring, never the other way round. How and
  // where can be left out. "as the leaves dance gently into the night", "while the bells ring".
  words.OUTRO_JOINERS = [
    'as', 'while', 'just as', 'and all the while'];

  words.OUTRO_THINGS = [
    ['the sun', ['sets', 'sinks', 'glows', 'shines', 'dips low', 'slips away', 'fades']],
    ['the moon', ['rises', 'glows', 'shines', 'climbs']],
    ['the stars', ['twinkle', 'shine', 'come out', 'glow', 'sparkle', 'shimmer']],
    ['the wind', ['blows', 'whispers', 'sings', 'dances']],
    ['the river', ['flows', 'sparkles', 'hums', 'glitters', 'shimmers', 'ripples', 'murmurs']],
    ['the waves', ['roll', 'sparkle', 'dance', 'whisper', 'shimmer', 'splash']],
    ['the leaves', ['drift', 'dance', 'rustle', 'twirl', 'flutter', 'swirl']],
    ['the clouds', ['drift', 'float', 'glide', 'glow', 'roll by', 'linger']],
    ['the birds', ['sing', 'fly home', 'glide', 'chirp', 'twitter', 'flutter by']],
    ['the bells', ['ring', 'chime', 'sing', 'peal']],
    ['the lanterns', ['glow', 'flicker', 'shine', 'sway', 'shimmer']],
    ['the flowers', ['sway', 'bloom', 'open', 'dance', 'nod']],
    ['the snow', ['falls', 'sparkles', 'glitters', 'drifts', 'settles', 'swirls']],
    ['the rain', ['falls', 'patters', 'sparkles', 'trickles']],
    ['the music', ['plays', 'drifts', 'floats', 'echoes', 'lingers', 'swells']],
    ['the candles', ['flicker', 'glow', 'shine', 'shimmer']]];

  words.OUTRO_MANNERS = ['softly', 'slowly', 'gently', 'quietly', 'peacefully', 'calmly', ''];

  words.OUTRO_WHERE = ['in the distance', 'far away', 'all around', 'once again', 'into the night',
    'one more time', 'all evening', '',
    'overhead', 'nearby', 'everywhere', 'by the shore'];

  // Closing phrases, so every sentence ends on a full picture.
  // Closing phrases that give the sentence a feeling or a small conclusion. All are positive in tone.
  words.MEANING_CLOSERS = ['and everyone feels at home', 'so the day ends in peace',
    'as hope returns to the village', 'and the heart feels light again',
    'leaving every visitor smiling', 'so friends gather to share a warm meal', 'and joy fills the whole town',
    'as kindness spreads from door to door', 'and the world feels gentle and kind',
    'showing that small things bring great happiness', 'and every stranger becomes a friend',
    'as love grows quietly in every heart', 'so courage is found in simple moments',
    'teaching us that patience brings the best rewards', 'and gratitude fills the evening air',
    'as dreams take flight over the hills', 'so the family laughs together until late',
    'and beauty is found in ordinary things', 'reminding everyone to be grateful for today',
    'as the community celebrates together', 'so a new beginning feels full of promise',
    'and peace settles over the whole valley', 'showing that friendship is the greatest treasure',
    'as every care melts away', 'and the world seems wonderfully full of possibility',
    'so hearts are open and free', 'as laughter echoes through the streets', 'and each small wish comes true',
    'proving that good things take time', 'as the people gather in happy harmony',
    'so the day closes with a grateful smile', 'and kindness is shared by all', 'leaving a feeling of wonder behind',
    'so every heart feels warm and content', 'and the spirit of generosity lives on',
    'showing that home is wherever love is', 'as the old stories bring everyone together',
    'so the journey ends in quiet joy', 'and every dream feels within reach',
    'as a gentle breeze carries good news', 'and the lesson is that sharing brings joy',
    'reminding us that every day holds a gift', 'so the whole family feels proud and loved',
    'and the morning brings a fresh and hopeful start', 'as wonder fills every heart',
    'so the evening ends with hugs', 'as cheerful voices fill the streets', 'leaving everyone grateful',
    'so everyone sleeps happily', 'and the memories are treasured', 'and the evening feels magical',
    'so everyone remembers it fondly',
    'and the friendship grows stronger', 'as everyone hugs goodbye', 'so the evening ends in laughter',
    'and everyone feels at ease', 'as everyone sings goodnight', 'so the evening feels magical',
    'so everyone feels thankful', 'as laughter rings through the house',
    'so the house is filled with laughter', 'and everyone sleeps soundly', 'and everyone feels cared for',
    'and everyone feels thankful', 'so the evening ends with cocoa', 'and everyone is smiling',
    'so everyone feels cheerful', 'and the evening is wonderful', 'leaving everyone delighted',
    'as everyone waves goodbye', 'so the memories are cherished', 'as everyone giggles',
    'and grandpa chuckles', 'so the cousins are delighted', 'as everyone hums along',
    'so everyone sleeps peacefully', 'leaving everyone cheerful', 'as friendship fills the evening', 'so the children are delighted', 'and the cousins cheer',
    'as the evening glows with kindness', 'so everyone feels grateful', 'and everyone is thankful'];

  // Closing phrases that end on a sound, a feeling or a happening, not on a place.
  words.MANNER_CLOSERS = ['as the music plays', 'as the bells ring', 'as the crowd cheers', 'as the wind picks up',
    'as the lanterns glow', 'as the drums beat', 'as the children laugh', 'as the church bells chime',
    'as the fountain splashes', 'as the river hums', 'as the lamps flicker', 'as the village wakes',
    'as the market buzzes', 'as the stars appear', 'as the kettle whistles',
    'as the carriage rolls by', 'as the boats drift in', 'as the day ends', 'as the town sleeps',
    'quietly and slowly', 'without a sound', 'softly and slowly', 'as the evening settles'];

  words.CLOSING_VERBS = ['sets', 'rises', 'goes down', 'fades', 'glows', 'shines', 'dips low', 'peeks out', 'sinks',
    'climbs', 'lights up', 'dims', 'warms the hills', 'glimmers', 'slips away', 'drops low', 'appears', 'lingers',
    'breaks through', 'spreads its light'];

  // Each closing thing comes with the verb that suits it: [thing, verb].
  words.CLOSING_THINGS = [['leaves', 'drift'], ['clouds', 'drift'], ['waves', 'roll'], ['petals', 'flutter'],
    ['sparks', 'rise'], ['feathers', 'drift'], ['ribbons', 'flutter'], ['flags', 'flutter'], ['branches', 'sway'],
    ['bubbles', 'float'], ['kites', 'glide'], ['ripples', 'spread'], ['lanterns', 'float'],
    ['dandelion seeds', 'drift'], ['candles', 'flicker'], ['stars', 'twinkle'], ['grasses', 'sway']];
}(window.PHRASE_WORDS = window.PHRASE_WORDS || {}));
