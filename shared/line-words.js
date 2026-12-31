/* line-words.js: what the story maker (shared/line-story.js) knows. Who likes what, who is afraid of whom, what is useless without what: the endings are built from these, so a line belongs here only if it is true in the story.
   Every name here has its drawing in line-things.js. The web app reads this file; for Jonemo tools/line_data.mjs makes core/line_data.h of it. In a poem line {x} is the name, {a x} the name with a or an, and a capital in the brackets gives a capital. */
window.LINE_WORDS = (() => {
  'use strict';
  const who = { baker: 'chef\'s hat', king: 'crown', wizard: 'wizard\'s hat', cowboy: 'cowboy hat', magician: 'top hat', clown: 'party hat', sailor: 'sailor\'s cap', pirate: 'pirate hat', viking: 'helmet with horns', builder: 'hard hat', professor: 'square cap', painter: 'beret', skier: 'woolly hat', farmer: 'straw hat', guard: 'tall furry hat', banker: 'bowler hat', jester: 'jester\'s hat', angel: 'halo', robot: 'antenna' };
  const noHat = ['king', 'angel', 'robot'];   // what they wear is not called a hat
  const sky = { sun: ['One sunny day', 'sunny'], rain: ['One rainy day', 'raining'], snow: ['One snowy day', 'snowing'], moon: ['One moonlit night', 'a moon'], stars: ['One starry night', 'the stars'], cloud: ['One cloudy day', 'cloudy'], wind: ['One windy day', 'windy'], rainbow: ['One rainbow day', 'a rainbow'] };
  const plurals = { ...Object.fromEntries('bear pig elephant camel dinosaur turtle sheep whale dog cake donut apple pear burger pumpkin mushroom banana carrot'.split(' ').map(n => [n, n + 's'])),  cheese: 'cheese', fish: 'fish', pizza: 'pizza', 'ice cream': 'ice cream', 'pair of cherries': 'cherries', strawberry: 'strawberries' };
  // who would eat what
  const sweet = ['cake', 'donut', 'ice cream', 'strawberry', 'apple', 'pear', 'pizza', 'burger'], green = ['apple', 'pear', 'banana', 'carrot', 'pumpkin', 'strawberry'];
  const eats = { bear: [...sweet, 'fish'], pig: [...sweet, 'pumpkin', 'cheese', 'mushroom'], elephant: [...green, 'cake'], camel: green, dinosaur: [...sweet, ...green.slice(2), 'fish'], turtle: [...green, 'mushroom'], sheep: ['apple', 'carrot', 'pumpkin', 'pear'], whale: ['fish', 'ice cream'], dog: ['burger', 'pizza', 'cheese', 'fish', 'cake'] };
  // a is afraid of b
  const fears = { mouse: ['cat', 'owl', 'snake', 'fox'], cat: ['dog', 'bear', 'dinosaur'], owl: ['bear', 'dinosaur', 'cat'], snake: ['owl', 'pig', 'bear'], fox: ['dog', 'bear', 'dinosaur'], dog: ['bear', 'dinosaur', 'elephant'], pig: ['bear', 'fox', 'dinosaur'], bear: ['dinosaur', 'elephant', 'hedgehog'], hedgehog: ['fox', 'owl', 'dog'], duck: ['fox', 'dog', 'cat'], rabbit: ['fox', 'dog', 'owl'], elephant: ['mouse', 'hedgehog', 'duck'], dinosaur: ['mouse', 'rabbit', 'duck'] };
  // what an animal wants, and why: the second line must rhyme with the thing, and be a joke that stands by itself
  const wants = [
    ['whale', 'boat', 'I\'m a whale, and I\'m tired of having to float.'], ['whale', 'cup', 'I\'ve started the sea, and I can\'t drink it up.'], ['whale', 'umbrella', 'I\'m wet all day long. It\'s no life for a fella.'],
    ['snake', 'boot', 'I\'ve only one end, so the one boot will suit.'], ['snake', 'ladder', 'It\'s half of a game if it\'s only an adder.'],
    ['owl', 'candle', 'I\'m up every night, and the dark\'s hard to handle.'], ['owl', 'letter', 'I keep asking Who, and I\'d like to know better.'],
    ['dinosaur', 'clock', 'I\'m sixty-five million years late. What a shock!'], ['dinosaur', 'rocket', 'A rock\'s on its way, and I\'d like to go block it.'], ['dinosaur', 'bone', 'I\'m one short, you see, at the place where I\'m shown.'],
    ['sheep', 'bed', 'I try counting sheep, but it\'s me in my head.'], ['hedgehog', 'balloon', 'The last one I had went away far too soon.'], ['hedgehog', 'heart', 'I\'m not good at hugs, but I\'d like to make a start.'],
    ['camel', 'glass', 'One drink every year, and I let this year\'s pass.'], ['camel', 'boat', 'The ship of the desert, they say. Does it float?'],
    ['giraffe', 'ladder', 'I can\'t reach the moon, and it makes me much sadder.'], ['giraffe', 'book', 'Small print is a long way to go for a look.'],
    ['mouse', 'cheese', 'I don\'t like to beg, so I\'m just saying please.'], ['mouse', 'house', 'It rhymes, and I feel that it\'s right for a mouse.'], ['mouse', 'castle', 'A hole in a wall, but with none of the hassle.'],
    ['cat', 'fish', 'I don\'t say it nicely. I\'m a cat. It\'s my wish.'], ['cat', 'bell', 'If I have the bell, then the mice cannot tell.'], ['cat', 'ball', 'I\'d push it off things and then look at it fall.'],
    ['dog', 'bone', 'I\'ve buried nine others, and where is unknown.'], ['dog', 'tree', 'I\'m asking you just for a friend, who is me.'],
    ['pig', 'broom', 'I\'d like to be clean, but there isn\'t the room.'], ['pig', 'cake', 'I\'ve had one today, but I had it by mistake.'], ['pig', 'balloon', 'When pigs fly, they say. Well, I\'d like to fly soon.'],
    ['snail', 'key', 'I\'ve locked myself out of the house. Yes, that\'s me.'], ['snail', 'car', 'I\'m going next door, and next door is so far.'], ['snail', 'wheel', 'I\'ve heard about speed, and I\'d like how it\'d feel.'],
    ['elephant', 'chair', 'The last one I sat on is still over there.'], ['elephant', 'book', 'I never forget, so I need just one look.'],
    ['penguin', 'lamp', 'It\'s dark half the year, and the rest of it\'s damp.'], ['penguin', 'kite', 'I\'m told I\'m a bird, and I\'d like it done right.'],
    ['ostrich', 'pan', 'I can\'t find the sand, so I\'ll hide where I can.'], ['ostrich', 'egg', 'I\'ve lost one. It\'s big, and it hasn\'t a leg.'], ['ostrich', 'kite', 'I have all the feathers. I don\'t have the height.'],
    ['duck', 'boat', 'I\'ve paddled for years. I would just like to float.'], ['duck', 'book', 'I\'ve only one word, and it\'s Quack. Take a look.'],
    ['rabbit', 'carrot', 'I had one before, and no, I didn\'t share it.'], ['fox', 'key', 'The hens changed the lock, and they did it for me.'], ['fox', 'crown', 'I\'d only be king on the days I\'m in town.'],
    ['bear', 'bed', 'I slept the whole winter. I\'m tired,|it said.'], ['bear', 'chair', 'The last one was small, and a girl had been there.'], ['bear', 'fish', 'I\'d catch one myself, but I\'d rather just wish.'],
    ['swan', 'flower', 'I\'ve looked at myself for the last half an hour.'], ['turtle', 'rocket', 'I\'m late. I set out with last year in my pocket.'], ['turtle', 'wheel', 'I\'ll race you again. Let us see how you feel.'],
  ].map(([who, what, why]) => ({ who, what, why }));
  // [what he had, what he got for it, how it turns out that he needs the first]. * : anything
  const useless = [
    ['key', ['house', 'castle'], 'The {x} was all his! There was one thing to see: / the door had been locked, and the {q} had the key.'],
    ['key', ['car'], 'The car was all his! There was one thing to see: / it wanted to start, and the {q} had the key.'],
    ['candle', ['cake'], 'The cake was all his, and his birthday that night. / It needed a candle. The {q} had a light.'],
    ['fish', ['pan'], 'The pan was all his. \'Now, what shall I cook? / A fish!\' said the {who}. The {q} had it. Look.'],
    ['egg', ['pan'], 'The pan was all his. \'Now, what shall I cook? / An egg!\' said the {who}. The {q} had it. Look.'],
    ['wheel', ['car'], 'The car was all his, and he tried to drive on. / It needed a wheel, and the wheel he\'d had was gone.'],
    ['cup', ['teapot'], 'The teapot was his, and he filled it right up. / The tea was just perfect. He hadn\'t a cup.'],
    ['glass', ['bottle'], 'The bottle was his, and he\'d waited. Alas, / he wanted to pour, and he hadn\'t a glass.'],
    ['book', ['lamp'], 'The lamp was all his, and it lit every nook. / \'And now,\' said the {who}, \'I shall sit with my book.\''],
    ['book', ['pair of glasses'], 'The glasses were his, and he put them on. Look! / He could read now, at last. He just hadn\'t a book.'],
    ['chair', ['television'], 'The TV was his, and a good show was there. / He went to sit down, and he hadn\'t a chair.'],
    ['bed', ['clock'], 'The clock was all his. It was midnight, it said. / \'It\'s late,\' said the {who}. \'I must go to my bed.\''],
    ['broom', ['house', 'castle'], 'The {x} was all his, and it filled him with gloom: / the dust was knee deep, and he hadn\'t a broom.'],
    ['flower', ['watering can'], 'The watering can was his, full to the top. / He looked for his flower to give it a drop.'],
    ['lamp', ['book'], 'The book was all his. He sat down in the park / and read one whole line of it. Then it got dark.'],
    ['cake', ['candle'], 'The candle was his, for his birthday. \'I\'ll make / a wish,\' said the {who}, and he looked for his cake.'],
    ['umbrella', '*', 'The {x} was all his, and he set off again. / One drop. Then another. And then came the rain.'],
  ].map(([had, got, end]) => ({ had, got, end }));
  // what it is like to be tiny and own the biggest one in the world
  const huge = { house: 'It has a front door and a very fine bell, / and he can\'t reach either. He says it went well.', cake: 'He\'s taken one bite. He is doing his best. / In nine hundred years he\'ll have eaten the rest.',
    bed: 'He climbed in one night. He\'s still looking, it\'s said, / for the edge, or the pillow, or some way out of bed.', chair: 'He\'d like to sit down on it, after all that. / He\'s halfway up one leg, and so is his hat.',
    drum: 'He hits it all day with the whole of his might, / and sometimes you hear it, on a very still night.', car: 'He can\'t reach the pedals. He can\'t reach the key. / He sits in it, though, and says \'Brrm\', happily.',
    boat: 'He sails it alone, and it takes him till three / to walk to the front of it, just for some tea.', book: 'He\'s reading it now, and he walks as he reads. / He\'s done the first word, and that\'s all that he needs.',
    television: 'He watches it nightly, right up by the screen. / It\'s mostly one dot, and the dot\'s mostly green.', balloon: 'He held it one moment, with all of his might. / The wind came. We think he\'s enjoying the flight.',
    boot: 'He tried it on once, and he went in headfirst. / He lives in the toe now. He says he\'s had worse.', crown: 'He put it on once, and it came to the ground. / He\'s king, so he says, of the part that\'s around.',
    candle: 'He can\'t blow it out, though he\'s tried it for weeks. / So no one gets sleep now, and nobody speaks.', clock: 'It ticks, and each tick knocks him flat on the ground. / He gets up by tock, and by then it\'s come round.',
    flower: 'He lay in its shade till a bee came along. / He isn\'t so sure now that small things aren\'t strong.', cup: 'He swims in it mornings. It\'s warm, and it\'s tea. / He\'d meant just to drink it. He looks out to sea.' };
  Object.assign(huge, { castle: huge.house, bell: huge.drum, rocket: huge.car, kite: huge.balloon, umbrella: huge.balloon }); for (const n of ['pizza', 'burger', 'cheese', 'donut', 'ice cream', 'apple', 'pumpkin', 'strawberry', 'pear', 'banana', 'egg']) huge[n] = huge.cake;
  // what people say, and what a line does that takes it word for word
  const sayings = {
    rain: '\'It\'s raining,\' he said once, \'cats and dogs.\' And it was. / The line doesn\'t ask. It just does what it does.', cake: '\'This job is a piece of cake!\' That\'s all he said. / The cake was a big one. It came down on his head.',
    pig: '\'I\'ll tidy,\' he said, \'on the day that pigs fly.\' / He had to start cleaning. A pig had gone by.', rocket: '\'It isn\'t,\' he said, \'rocket science, you know.\' / It was, after that. It went three, two, one, go.',
    fish: '\'I\'ve got bigger fish to fry,\' he said. \'So there.\' / The fish was much bigger. It gave him a stare.', tree: '\'You\'re barking,\' he said, \'up the wrong tree, my friend.\' / There was one. It barked, and it barked without end.',
    castle: '\'Please hold the fort for me,\' he heard at the door. / He\'s held it since Monday. His arms are quite sore.', bell: '\'I think that rings a bell,\' he said, as you do. / It rang until Tuesday. The neighbors came, too.',
    elephant: '\'Let\'s talk of the elephant here in the room.\' / There wasn\'t one till then. It came and sat. Boom.', cheese: '\'I\'ll soon be the big cheese around here,\' he once cried. / He was. He had holes in him all down one side.',
    kite: '\'Oh, go fly a kite!\' he said once, in a huff. / He went up with it. It was windy enough.', hat: '\'I\'ll eat my own hat if I\'m wrong!\' he had said. / He was. It was chewy. He\'d rather have bread.',
    star: '\'One day I\'ll be a star!\' he had frequently said. / He was. He had points, and he hung by a thread.', clock: '\'How time flies!\' he said at the end of the day. / The clock gave a hop, and it flew right away.', moon: '\'I\'m over the moon!\' he said once, being glad. / It\'s cold on the moon, and he looked rather sad.' };
  const round = ['ball', 'wheel', 'apple', 'pumpkin', 'donut', 'egg'], small = ['mouse', 'snail', 'hedgehog', 'rabbit', 'duck', 'turtle'], middle = ['cat', 'dog', 'owl', 'penguin', 'pig', 'fox', 'sheep', 'swan'], large = ['bear', 'camel', 'elephant', 'giraffe', 'dinosaur', 'ostrich'];
  const flat = ['cake', 'chair', 'car', 'house', 'present', 'boot', 'drum', 'cheese', 'bed', 'television', 'pan', 'cup', 'teapot', 'book', 'clock', 'lamp', 'castle', 'pumpkin', 'ball', 'bell', 'boat', 'wheel', 'burger', 'watering can'];
  const high = ['apple', 'pear', 'star', 'kite', 'balloon', 'key', 'heart', 'lamp', 'bell', 'banana', 'pair of cherries', 'crown', 'moon', 'diamond', 'letter', 'fish', 'cake', 'ice cream', 'clock', 'boot', 'umbrella', 'guitar', 'trumpet', 'present', 'donut', 'cheese', 'strawberry', 'lollipop', 'trophy', 'magnet'], long = ['giraffe', 'elephant', 'ostrich', 'dinosaur'];
  return { who, noHat, sky, plurals, eats, fears, wants, useless, huge, sayings, round, small, middle, large, flat, high, long };
})();
