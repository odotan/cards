/* Dictionary: story.js
   Story parts: names, joiners, verbs, reasons, relatives, reactions, plans, events and pets.
   Part of "Natural language to BIP39 seed phrase". Written for this project.
   Word lists only, no logic. The page code reads them from window.PHRASE_WORDS.
   The lists only shape the random sentences the page suggests. They play no
   part in turning a phrase into a seed, so editing them never changes the seed
   of a phrase you already have. */
(function (words) {
  'use strict';

  // ---- Story sentences ----
  // A sentence tells a small story: someone does something somewhere, someone close to them reacts,
  // and something follows from it, such as "Maya is carrying a big yellow kite across a quiet harbor
  // while her best friend Leo claps along so she decides to throw a party for the whole street".
  // Names carry many bits in one word, so a story stays short. Names are written with a capital,
  // which makes no difference unless case sensitive is on. Only plain, common names: none that is also
  // an everyday word (Grace, Rose, Mark), a brand (Wendy, Max), or easy to spell another way (Sara, Zoe).
  words.SHE_NAMES = ['Emma', 'Olivia', 'Mia', 'Ava', 'Nora', 'Lucy', 'Ella', 'Anna', 'Kate', 'Amy', 'Maria', 'Clara',
    'Laura', 'Julia', 'Nina', 'Molly', 'Hannah', 'Emily', 'Charlotte', 'Alice', 'Jane', 'Lisa', 'Helen',
    'Irene', 'Linda', 'Paula', 'Rita', 'Tina', 'Martha', 'Susan', 'Fiona', 'Vera', 'Diana', 'Jessica',
    'Amelia', 'Carol'];

  words.HE_NAMES = ['Noah', 'Liam', 'Ethan', 'Leo', 'Adam', 'David', 'Daniel', 'Ben', 'Sam', 'Tom', 'Oscar', 'Felix',
    'Hugo', 'Luke', 'Harry', 'James', 'William', 'Charlie', 'Andrew', 'Robert', 'Jacob', 'Henry', 'Oliver',
    'Thomas', 'Peter', 'Paul', 'Simon', 'Martin', 'Arthur', 'George', 'Edward', 'Joel', 'Kevin', 'Nathan',
    'Owen', 'Ryan', 'Toby', 'Vincent', 'Walter', 'Julian', 'Gabriel', 'Alex', 'Jonah', 'Isaac', 'Craig',
    'Dave', 'Michael', 'Ted'];

  // Words that join a second result onto the first without needing a comma or a full stop, in place of
  // "and then": "until the market opens just as the bells ring across town".
  words.RESULT_JOINERS = [
    'just as', 'after which', 'at which point', 'which is why', 'and a little later', 'right when',
    'the moment', 'and before long', 'and hence', 'and just then', 'and that is when',
    'and right after that', 'and afterwards', 'and suddenly', 'and finally', 'and eventually',
    'and meanwhile', 'and shortly afterwards'];

  // What the main character does to a thing or an animal.
  words.OBJECT_VERBS = [
    'carrying', 'painting', 'decorating', 'holding', 'wrapping', 'polishing', 'delivering', 'balancing',
    'lifting', 'sharing', 'selling', 'buying', 'drawing', 'cleaning', 'hiding', 'showing off', 'unwrapping',
    'admiring', 'finding', 'packing', 'sketching', 'photographing', 'borrowing', 'choosing', 'picking up',
    'bringing home', 'taking home', 'showing', 'returning', 'lending'];

  words.ANIMAL_VERBS = [
    'feeding', 'following', 'watching', 'drawing', 'sketching', 'painting', 'photographing', 'admiring',
    'spotting', 'waving at', 'cheering on', 'visiting', 'greeting', 'calling to'];

  // Where it happens: a preposition of place, which suits any verb ("painting a boat near a lake"),
  // never one of motion ("holding a sail around mountains").
  words.STORY_PREPS = ['near', 'beside', 'in front of', 'behind', 'next to', 'by',
    'alongside', 'opposite', 'not far from'];

  // Why it happens. Each reason starts with "as", since "because" is a BIP39 word.
  words.REASONS = ['as it is market day', 'as it is the first day of spring',
    'as the circus is in town', 'as the town is having a festival', 'as it is a holiday',
    'as it is the last day of school', 'as the whole family is visiting',
    'as the snow has finally come', 'as the harvest is ready', 'as it is a birthday',
    'as the boats are coming home', 'as the fair opens today', 'as summer has begun',
    'as the new bridge is finished', 'as the garden is in bloom', 'as grandma is coming to visit',
    'as the band is in town', 'as the cherries are ripe', 'as the parade starts soon',
    'as the school play is tonight', 'as the new baby is home', 'as the moon is full',
    'as the river is warm', 'as it is a wedding day', 'as the sun is shining',
    'as it is the weekend', 'as the cousins are visiting', 'as the shop is having a sale',
    'as it is a snow day', 'as the roses are blooming', 'as the library is open late',
    'as school is out', 'as the carnival is here', 'as the ferry is running',
    'as the strawberries are ripe', 'as the new park opened', 'as the lake is calm',
    'as the kites are flying', 'as the bakery smells wonderful', 'as the music festival starts',
    'as the orchard is full of apples', 'as the leaves are turning gold',
    'as the puppy is finally home', 'as the wind is just right', 'as it is a new year',
    'as the stars are bright', 'as the tide is out', 'as the bread is fresh',
    'as the bakery is giving out samples', 'as the sky is clear', 'as grandpa is turning ninety',
    'as the carnival is starting', 'as the farmers are bringing in the hay', 'as the swallows are back',
    'as grandma is baking pies', 'as the streets are decorated', 'as the dancers are rehearsing',
    'as the tulips are blooming', 'as the snowmen are melting', 'as grandma is visiting',
    'as the plums are ripe', 'as the swans are back', 'as the circus has arrived',
    'as the lilacs are blooming', 'as the dancers are performing', 'as the apples are ripe', 'as the pancakes smell wonderful', 'as the bells are ringing',
    'as the children are on vacation', 'as the choir is performing', 'as the gardens are blooming',
    'as everyone is in a cheerful mood', 'as the lanterns are lit', 'as the cookies smell wonderful',
    'as the band is performing', 'as the parks are full of flowers', 'as the meadows are blooming',
    'as the lambs are born', 'as the skies are clear', 'as the cousins are arriving',
    'as the berries are ripe', 'as the sunflowers are tall',
    'as the bakery is celebrating', 'as everyone is invited'];

  // Someone close to the main character, with the names that suit them: [word, 'f' | 'm' | 'any'].
  words.RELATIVES = [['little brother', 'm'], ['little sister', 'f'], ['big brother', 'm'], ['big sister', 'f'],
    ['best friend', 'any'], ['grandmother', 'f'], ['grandfather', 'm'], ['aunt', 'f'], ['uncle', 'm'],
    ['cousin', 'any'], ['twin sister', 'f'], ['twin brother', 'm'], ['baby brother', 'm'],
    ['baby sister', 'f'], ['teacher', 'any'], ['father', 'm'], ['mother', 'f'], ['classmate', 'any'],
    ['old friend', 'any'], ['piano teacher', 'any'], ['godmother', 'f'], ['godfather', 'm'], ['coach', 'any'],
    ['stepmother', 'f'], ['stepfather', 'm'], ['grandma', 'f'], ['grandpa', 'm'], 
    ['auntie', 'f'], ['babysitter', 'any'], ['tutor', 'any'],
    ['schoolmate', 'any'], ['playmate', 'any'], ['teammate', 'any'], 
    ['nanny', 'f']];

  // How they react: one person, present tense.
  words.REACTIONS = ['watches in wonder', 'laughs out loud', 'claps along', 'cheers loudly', 'takes a photo',
    'joins in', 'starts to dance', 'sings along', 'hums a tune', 'waves from the window', 'holds the door',
    'hands out snacks', 'counts to ten', 'tells a joke', 'rings a bell', 'plays the guitar', 'blows bubbles',
    'throws confetti', 'draws a picture', 'writes a song', 'makes tea', 'bakes cookies', 'reads the map',
    'points the way', 'gathers flowers', 'builds a sandcastle', 'flies a kite',
    'feeds the ducks', 'whistles a tune', 'shouts hooray', 'takes notes', 'films everything', 'beats a drum',
    'plays the flute', 'picks apples', 'waters the plants', 'sets the table', 'lights the lanterns',
    'hangs up flags', 'dances a little', 'jumps for joy', 'smiles from ear to ear', 'keeps the beat',
    'brings a blanket', 'holds the ladder', 'carries the basket', 'shares an orange', 'paints a picture',
    'reads a story aloud', 'plays the piano', 'brings lemonade', 'hands out balloons', 'grabs a camera',
    'claps twice', 'nods happily', 'whistles along', 'bakes a pie', 'pours the tea', 'ties a ribbon',
    'opens the gate', 'rings the doorbell', 'climbs a tree', 'makes a wish', 'picks some flowers',
    'plays the drums', 'learns the steps', 'gives a thumbs up', 'cheers from the porch', 'writes it all down',
    'sketches the scene', 'counts the stars', 'starts a song', 'brings the music', 'hangs the lights',
    'shares a sandwich', 'hugs everyone', 'runs to help', 'carries the ladder', 'holds the umbrella',
    'feeds the cat', 'walks the dog', 'sweeps the porch', 'folds paper boats', 'blows a whistle',
    'sends a message', 'waves a flag', 'plays the trumpet', 'sings a lullaby',
    'pops some popcorn', 'tells a story',
    'claps happily', 'waves a scarf', 'bakes muffins', 'pours lemonade', 'hums along', 'whistles happily',
    'grabs a sketchbook', 'sketches everything', 'plays the ukulele', 'plays the accordion',
    'plays the harmonica', 'plays the cello', 'strums a banjo', 'beats a tambourine', 'reads a fairy tale',
    'brings cupcakes', 'brings sandwiches', 'brings blankets', 'brings biscuits', 'makes hot cocoa',
    'makes pancakes', 'makes lemonade', 'hangs bunting', 'hands out cupcakes', 'hands out lollipops',
    'gives a big hug', 'takes photos', 'knits a scarf', 'sweeps the steps', 'waters the roses',
    'throws petals', 'sprinkles glitter', 'dances along', 'skips along', 'jumps up and down',
    'laughs happily', 'giggles', 'smiles warmly', 'grins widely', 'nods along'];

  // What follows: a plan after "decides to", or an event after "till" or a joining word. A joining word is
  // used once in a sentence, so "and afterwards" or "and hence" never comes twice.
  words.PLANS = ['throw a party for the whole street', 'open a little bakery', 'start a band',
    'paint the whole house yellow', 'build a treehouse', 'plant a big garden', 'write a book about it',
    'sail around the island', 'teach the town to dance', 'bake a cake for everyone', 'enter it in the summer fair', 'show it to the whole school', 'hang it in the kitchen', 'take it to the beach',
    'make it a family tradition', 'share it with the village', 'keep it as a lucky charm',
    'send a postcard to grandma', 'learn to play the violin', 'climb the tallest hill',
    'visit every museum in town', 'cook dinner for everyone', 'name it after the dog', 'put on a little show',
    'sing a song about it', 'sleep under the stars', 'plant a tree by the river', 'paint a mural on the wall',
    'organize a picnic in the park', 'build a tiny boat', 'invite the whole class over', 'start a garden club',
    'make lemonade for the street', 'build a raft', 'paint it bright blue', 'write a poem about it',
    'take it to grandma', 'ride a bike to the lake', 'open a lemonade stand',
    'teach the whole class', 'build a kite', 'bake bread for the market', 'plant sunflowers', 'make a scrapbook',
    'start a book club', 'visit the zoo', 'learn to sail', 'hang lanterns in the garden', 'build a snowman',
    'make pancakes for everyone', 'go camping by the lake', 'knit a scarf for everyone',
    'draw a map of the town', 'start a choir', 'decorate the whole porch', 'carve a pumpkin',
    'build a birdhouse', 'have a picnic on the hill', 'go fishing at dawn', 'paint the fence',
    'learn to juggle', 'plant roses by the door',
    'knit scarves for everyone', 'go sledding', 'sew a quilt',
    'paint the mailbox', 'bake gingerbread', 'go stargazing', 'go to the circus', 'bake a pie for grandpa',
    'bake cookies for everyone', 'organize a bake sale', 'sew a costume', 'paint the shutters',
    'sew a pillow', 'paint the birdhouse', 'bake scones for tea', 'knit mittens for the cousins',
    'go hiking in the hills', 'bake cupcakes for the class',
    'go berry picking', 'bake muffins for grandma', 'knit socks for grandpa', 'go sledding with the cousins',
    'go rowing with grandpa', 'paint pictures of the boats',
    'knit a scarf for grandpa', 'go canoeing with the cousins', 'organize a puppet show',
    'go swimming with the cousins', 'bake pretzels for everyone', 'plant pansies in the flowerpots',
    'go stargazing with grandpa', 'pick strawberries in the fields', 'go skating with the cousins',
    'paint the treehouse', 'plant tulips in the flowerpots',
    'go hiking with grandpa', 'pick daisies for grandma', 'bake a strawberry tart', 'paint seashells',
    'go berry picking with grandma', 'bake muffins for the teacher', 'knit scarves for the cousins'];

  words.EVENTS = ['the whole street joins in', 'the sun comes up', 'everyone is laughing', 'the music starts', 'the stars come out', 'the band starts to play',
    'the crowd starts cheering', 'the bell rings for supper', 'the rain stops', 'a rainbow appears',
    'the baby wakes up smiling', 'the boats come home', 'the lights come on', 'the whole town is singing',
    'the bakery opens its doors', 'the children start to dance', 'the kettle starts to sing',
    'the ice cream truck arrives', 'the birds start singing', 'the dog wags its tail',
    'the moon rises over the hill', 'the parade comes around the corner', 'the teacher rings the bell',
    'everyone sits down to eat', 'the fireworks begin', 'the garden fills with friends',
    'the train pulls into the station', 'the first star appears',
    'the market opens', 'the kites fill the sky', 'the clock strikes noon', 'the whole family arrives',
    'the band plays one more song', 'the bus arrives', 'the cake comes out of the oven', 'the mail arrives',
    'the circus tent goes up', 'the river sparkles in the sun', 'the bells ring across town',
    'grandpa starts to sing', 'the lanterns light up the square', 'the tea is ready', 'the sky turns pink', 'the wind carries the music', 'the flowers open',
    'the cat curls up by the fire', 'the street fills with music', 'the fair lights come on',
    'the ferry comes in', 'the waves roll in', 'the class starts singing', 'everyone gets a slice of cake',
    'the orchestra begins', 'the curtain goes up', 'the town square fills up', 'the whole room is smiling',
    'the soup is ready', 'the first snowflake lands', 'the photo is taken', 'the balloons float up', 'the doors open',
    'the kettle whistles', 'the lanterns are lit', 'grandma arrives', 'the band starts playing',
    'everyone claps', 'everyone cheers', 'everyone starts dancing', 'the fair opens', 'the circus begins',
    'the choir sings', 'the flowers bloom', 'the orchestra plays', 'the teacher smiles', 'supper is served',
    'breakfast is served', 'the bonfire crackles', 'the ducks waddle by', 'the carousel starts',
    'the bakery bell rings', 'the kittens wake up', 'the dancers bow', 'the fountain starts',
    'the candles are lit', 'everyone sings along', 'the kettle boils', 'the bonfire glows',
    'the bakery bell chimes', 'the church bells chime', 'the dancers twirl', 'the doorbell chimes',
    'the swallows swoop by', 'the fireflies twinkle', 'the chickens cluck', 'the cows moo',
    'the teapot whistles', 'the guests sit down', 'grandpa hums along', 'the bells chime',
    'the pancakes sizzle'];

  // A pet that comes along and what it is doing, without a name.
  words.PETS = ['dog', 'cat', 'puppy', 'kitten', 'parrot', 'pony', 'goat', 'duck', 'rabbit', 'hamster',
    'turtle', 'lamb', 'donkey', 'chick', 'piglet', 'calf',
    'bunny', 'kitty', 'pup', 'duckling', 'parakeet', 'canary', 'gerbil'];

  // What a pet does while it comes along. Every pet can take the shared actions, and each kind of pet
  // has its own, so a kitten never wags its tail and a turtle never trots.
  words.PET_SHARED_ACTIONS = ['following close behind', 'looking very proud', 'napping in the shade',
    'staying close',
    'dozing nearby', 'tagging along', 'peeking out', 'waiting patiently', 'sitting nearby'];

  words.PET_ACTIONS = {
    dog: ['wagging its tail', 'chasing butterflies', 'running in circles', 'trotting alongside',
      'playing with a ball', 'sniffing the flowers'],
    cat: ['chasing butterflies', 'purring on the windowsill', 'stretching in the sun', 'sleeping in the basket',
      'playing with a ball of yarn', 'peeking out of the bag'],
    parrot: ['singing along', 'flapping its wings', 'whistling a tune', 'perched nearby'],
    pony: ['trotting alongside', 'swishing its tail', 'munching on hay', 'carrying the bags'],
    goat: ['trotting alongside', 'munching on grass', 'jumping around', 'chasing butterflies'],
    duck: ['waddling behind', 'splashing in a puddle', 'quacking happily'],
    chick: ['hopping ahead', 'peeping happily', 'waddling behind'],
    rabbit: ['hopping ahead', 'munching on a carrot', 'twitching its nose', 'peeking out of the bag'],
    hamster: ['peeking out of the bag', 'stuffing its cheeks', 'sleeping in the basket'],
    turtle: ['crawling slowly behind', 'resting in the sun', 'peeking out of its shell'],
    piglet: ['rolling in the mud', 'trotting alongside', 'sniffing the flowers'],
  };

  words.PET_KIND = { dog: 'dog', puppy: 'dog', cat: 'cat', kitten: 'cat', parrot: 'parrot', pony: 'pony',
    donkey: 'pony', goat: 'goat', lamb: 'goat', calf: 'goat', duck: 'duck', chick: 'chick', rabbit: 'rabbit',
    hamster: 'hamster', turtle: 'turtle', piglet: 'piglet', bunny: 'rabbit', kitty: 'cat', pup: 'dog',
    duckling: 'duck', parakeet: 'parrot', canary: 'parrot', gerbil: 'hamster' };

  // How the second sentence starts. A phrase is two sentences: the scene, then a short conclusion,
  // such as "in the end she decides to start a band" or "by sunset the whole street joins in".
  // The two sentences are kept apart by a double space, with no full stop, so the phrase gives the same
  // seed whether it is typed with one space or two.
  words.CONCLUSION_STARTS = ['so', 'in the end', 'at last', 'before long', 'soon', 'by evening', 'that night',
    'by sunset', 'later on', 'after a while', 'by night', 'that evening', 'by bedtime', 'the next day',
    'by teatime', 'after that', 'by supper', 'that weekend', 'all in all', 'by morning'];

  // How a second scene starts, when one is needed for a long seed.
  words.SCENE_LINKS = [
    'and later that day', 'and the next morning', 'and that evening', 'and a week later',
    'and the following summer', 'and after lunch', 'and afterwards', 'and on Sunday', 'and after supper',
    'and at teatime', 'and the following Saturday', 'and on Monday', 'and at bedtime', 'and after breakfast'];
}(window.PHRASE_WORDS = window.PHRASE_WORDS || {}));
