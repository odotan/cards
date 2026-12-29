/* story.js: the story that a new wallet is made from, for the web app and Jonemo alike: its sentences and all of its words.
   The web app reads this file (js/story.js); for Jonemo tools/story_data.mjs makes core/story_data.h of it (core/story.c).
   A story is four short sentences. Every {place} in them is one choice, made with the device's own secure random numbers, evenly and apart from the others, and only the choices
   count: 128 bits and a little more, whatever the story, so 12 seed words take one story and 24 take two. A seed comes only from the text, so a change here never changes a wallet that is there already.
   Rules for a word: plain, friendly, one spelling, one word; not on the BIP39 list, nor made from a word that is; not two real words in one; no other word of its list is a letter away or sounds the same.
   No choice of a list may be the beginning of another one, so a story can be read back in one way only: esp32/tests/host/story-check.mjs looks at all of this. */
window.SHARED_STORY = (() => {
  'use strict';
  const list = t => t.trim().split(/\s+/);
  const words = {
    she: list(`Abigail Agnes Alice Amy Audrey Barbara Beatrice Bridget Camilla Cecilia Clara Cordelia Daphne Dorothy Eleanor Emily Emma Fiona Florence Gertrude
      Gloria Hannah Harriet Helen Henrietta Hilda Imogen Irene Jasmine Jennifer Jessica Judith Julia Juliet Kimberly Laura Lavinia Linda Lucy Lydia Mabel
      Margaret Maria Marjorie Martha Matilda Melissa Mildred Miranda Muriel Nancy Natalie Nora Octavia Olivia Ophelia Penelope Petunia Phoebe Priscilla Rosa
      Rosalind Ruth Sabrina Samantha Sandra Sophia Stella Susan Sylvia Tabitha Tina Ursula Vanessa Vera Veronica Victoria Vivian Wendy Winifred Yolanda
      Zelda Zoe`),
    he: list(`Adam Albert Alfred Andrew Archibald Arthur Barnaby Benedict Bernard Boris Caleb Cedric Charlie Clarence Clifford Cornelius Curtis Daniel David Dennis
      Desmond Dexter Edgar Edward Elmer Ethan Eugene Felix Ferdinand Fergus Francis Frederick George Gilbert Gordon Gregory Gustav Harold Harry Hector Henry
      Herbert Horace Howard Hubert Hugo Ignatius Ivan Jacob James Jasper Jonathan Joseph Julius Justin Kenneth Kevin Leo Leopold Liam Lionel Luke Magnus
      Malcolm Marcus Martin Maurice Maxwell Morris Noah Norman Oliver Oscar Oswald Otto Paul Percival Peter Quentin Ralph Randolph Reginald Robert Rodney
      Roger Roland Rufus Rupert Russell Samuel Sebastian Seymour Sheldon Simon Stanley Theodore Thomas Timothy Tobias Ulysses Vernon Vincent Virgil Wallace
      Walter Wesley Wilbur William Winston Zachary`),
    moods: list(`acclaimed adorable adventurous allergic ambitious ambivalent amphibious anonymous anxious apologetic aristocratic astonished attentive bashful
      bilingual boastful broody bubbly caffeinated camouflaged cautious celebrated chatty cheerful chivalrous clumsy competitive confused courageous
      courteous cunning dapper delighted determined diligent diplomatic disappointed disguised distinguished dramatic eccentric ecstatic eloquent elusive
      embarrassed enchanted energetic enigmatic enthusiastic fearless feisty flamboyant flustered forgetful frantic freckled furious fussy generous giggly
      glamorous gloomy gorgeous grateful grinning grumpy haunted heroic hesitant hopeful hypothetical illustrious immaculate immortal impatient indecisive
      infamous inflatable inquisitive insistent intergalactic invincible invisible jolly legendary medieval melancholy meticulous mischievous misunderstood
      modest mysterious mythical nervous nocturnal nomadic nostalgic obedient oblivious offended optimistic peaceful persistent pessimistic philosophical
      playful poetic polite practical prehistoric prestigious psychic punctual quirky rebellious reliable reluctant resilient respectable restless
      revolutionary romantic sarcastic secretive sensitive sentimental serene sincere sleepy smitten sneaky sneezing snoring solitary sophisticated
      speechless spontaneous spooky sporty squeaky stoic stubborn studious superstitious suspicious talkative telepathic theatrical thirsty ticklish timid
      unforgettable unlucky unstoppable vegetarian Victorian vigilant wandering whimsical witty wobbly yawning`),
    looks: list(`aerodynamic autographed baked bewitched bottomless bouncy ceramic cheesy collapsible concrete confiscated counterfeit creamy crispy crooked crumbly
      crumpled crunchy decorative deluxe digestible edible educational embroidered expensive fluffy fluorescent forbidden frosty furry futuristic fuzzy
      gigantic golden greasy hopping humming hydraulic knitted leaking leather lopsided luminous marinated mechanical miniature minty muddy official
      ornamental perfumed pickled plaid porcelain priceless purple radioactive rectangular rusty salty scarlet scented scrambled shapeless silky slippery
      soggy sparkling spicy sticky stolen striped tattered ticking transparent triangular tropical turquoise unbreakable unfinished unused volcanic
      whistling wicker wireless wooden worthless zesty`),
    jobs: list(`accountant acrobat admiral ambassador animator announcer archaeologist architect astronaut auctioneer auditor ballerina banker barber barista
      beautician billionaire biologist botanist bouncer butcher butler calligrapher carpenter cartographer cashier chancellor chauffeur chemist
      choreographer cobbler comedian commander composer conductor courier dancer designer detective diplomat diver drummer economist editor electrician
      emperor engineer engraver explorer exterminator farmer fencer florist forester gardener geologist gladiator golfer gondolier governor guitarist
      gymnast hermit historian hypnotist illustrator inspector interpreter inventor janitor jester jockey journalist juggler lawyer lecturer librarian
      magician mathematician mayor merchant mime mountaineer negotiator ninja novelist optician organist painter paramedic pharmacist philosopher
      photographer physicist pianist pirate plumber potter president princess professor programmer puppeteer ranger receptionist referee rower scientist
      sculptor secretary senator sergeant shepherd singer sommelier soprano sprinter statistician sultan surfer surgeon surveyor swimmer tailor tambourinist
      translator treasurer trombonist trucker tutor tycoon umpire valet ventriloquist veterinarian viking violinist waiter welder wizard wrangler wrestler
      zoologist`),
    things: list(`abacus accordion acorn almanac almond ambulance amulet anvil apricot apron aquarium artichoke artifact asteroid atlas bagel baguette bakery balloon
      barometer barricade bassoon battery beaker beanie beret biscuit blazer blender bobbin bongo bonnet bonsai boomerang bottle boulder bouquet bowl
      bracelet brochure brooch brownie bucket buckle bugle bulldozer bungalow burrito buzzer cabinet calculator calendar cameo candle canister cantaloupe
      cape capsule carafe caramel cardigan carousel carriage cashew casserole catamaran catapult cauldron cauliflower cello certificate chandelier chariot
      chimichanga chisel clarinet clasp clementine colander comet compass computer contraption convertible cooker coupon cracker cranberry crate cravat
      crayon crib croissant crumpet cubicle cucumber cupola curler custard daffodil daisy dandelion detector dictionary dinghy diploma dirigible drawer
      dresser drone dumpling dumpster dungeon dynamo easel emerald enchilada encyclopedia escalator espresso fajita falafel faucet fern folder fountain
      freezer frisbee fritter funnel futon galosh gargoyle garland garter gazebo generator geranium geyser gizmo glacier glider goblet goggle gondola gong
      gramophone gyroscope harmonica harp helicopter hinge hoop hydrant icicle igloo invoice jacuzzi jeep jersey joker jukebox kayak kazoo keg kennel kettle
      kilt kimono kiosk knob ladle lagoon lantern lasso lectern ledger lever limousine locket locomotive lollipop loom lozenge lullaby macaroon magazine
      magnolia mandolin maraca marionette marker marshmallow mattress megaphone melon memo memoir meteorite metronome microscope mistletoe mitten modem
      monocle mop mosaic mug mural nectarine needle nozzle nugget obelisk oboe orchid ornament ottoman pagoda pamphlet pansy papaya parachute parasol parcel
      parka parsnip pastry pavilion peach pearl pebble pecan pedestal pellet pendant pendulum periscope petunia piccolo pickle pillar pillow pistachio
      pitcher platter plinth plum plunger podium polka pomegranate poncho poster potion pouch pretzel projector propeller puddle pulley quiche quilt racket
      radiator radish raft ramekin raspberry ravioli receipt refrigerator riddle rosette rudder sandal sandwich satchel satellite saucer sauna saxophone
      scaffold scanner scone scooter scroll sculpture shallot shawl shirt shovel shower shrub silo skillet sled smoothie sneaker snorkel sofa sombrero
      sorbet sousaphone souvenir spade sparkler spatula speedometer sponge spool sprinkler sprout squash stapler statue stencil stethoscope sticker stiletto
      stirrup stroller strudel stump sundae sweater taco talisman tambourine tangerine tango tapestry tart telephone telescope television terrarium thermos
      thimble throne tiara tile toaster toboggan toffee tortilla toupee towel tractor trailer tram trampoline trapeze triangle tricycle trident trinket
      tripod trolley trombone truffle tuba tulip tunic turbine turnip turret tutu tuxedo unicycle vase vat ventilator visor voucher waffle waltz wand whisk
      whistle widget wig wigwam wreath wrench xylophone yacht zipper zucchini`),
    animals: list(`albatross alligator alpaca anchovy antelope armadillo baboon badger barnacle barracuda beagle beaver beetle bison bunny buzzard camel canary caribou
      caterpillar centipede chameleon cheetah chick chimpanzee chinchilla chipmunk clam cockatoo condor corgi cougar crab crocodile cuckoo dalmatian eel elk
      emu falcon ferret finch gazelle gecko gerbil halibut heron hippo hornet hyena iguana impala jackal kestrel koala labrador lemur llama locust mackerel
      magpie mammoth manatee mastiff meerkat mermaid mink mole mongoose moose moth narwhal newt ocelot octopus opossum orangutan otter owl parakeet penguin
      pheasant piglet piranha platypus poodle porcupine puffin pug puma python rhino robin rooster salamander sardine shark skunk sloth slug snail spaniel
      sparrow squid stallion stork swan tapir tarantula termite terrier toucan trout unicorn vulture walrus warthog wolverine wombat woodpecker yak`),
    places: list(`Alabama Alaska Alberta Amsterdam Andorra Antarctica Antwerp Argentina Arizona Armenia Athens Atlanta Auckland Bali Baltimore Bangkok Barcelona Bavaria
      Beijing Belgium Bergen Berlin Bermuda Bolivia Borneo Boston Botswana Brasilia Brittany Brooklyn Brussels Bucharest Budapest Bulgaria Burgundy Cairo
      Cambodia Cardiff Casablanca Chicago Colombia Colorado Copenhagen Cornwall Croatia Cuba Cyprus Dallas Delaware Delhi Denver Detroit Dresden Dubai
      Dublin Ecuador Edinburgh Estonia Ethiopia Fiji Finland Florence Florida Geneva Ghana Glasgow Greenland Guatemala Haiti Hamburg Havana Hawaii Helsinki
      Honduras Houston Idaho Indonesia Iowa Ireland Istanbul Jakarta Jamaica Kansas Kentucky Kenya Krakow Kyoto Laos Lapland Latvia Leipzig Lima Lisbon
      London Louisiana Lyon Madagascar Madrid Malaga Malaysia Malta Manila Manitoba Melbourne Memphis Miami Michigan Milan Minnesota Missouri Monaco
      Mongolia Montana Montreal Morocco Mumbai Munich Nairobi Namibia Naples Nashville Nebraska Nepal Nevada Nicaragua Norway Oklahoma Oman Ontario Orlando
      Osaka Oslo Panama Paraguay Paris Patagonia Peru Philadelphia Phoenix Pittsburgh Porto Portugal Prague Provence Qatar Quebec Riga Romania Rotterdam
      Salzburg Santiago Sarajevo Sardinia Scotland Seattle Senegal Seoul Seville Shanghai Siberia Sicily Singapore Sofia Stockholm Switzerland Sydney
      Tasmania Tennessee Texas Thailand Tokyo Tonga Toronto Transylvania Trinidad Tunisia Tuscany Uganda Uruguay Utah Valencia Vancouver Venice Vermont
      Verona Vienna Vietnam Wales Warsaw Wisconsin Wyoming Yukon Zagreb Zurich`),
    got: ['adopted', 'befriended', 'bought', 'flattered', 'insulted', 'interviewed', 'invented', 'lost', 'married', 'met', 'photographed', 'polished', 'serenaded', 'stole', 'tamed', 'tickled'],
    quirks: ['ate', 'begged for', 'craved', 'detested', 'insisted on', 'juggled', 'licked', 'reeked of', 'smuggled', 'sneezed at', 'was allergic to', 'was full of', 'was made of', 'was obsessed with', 'was terrified of', 'whistled at'],
    bonds: ['adored', 'barked at', 'belonged to', 'flirted with', 'impersonated', 'listened to', 'was haunted by', 'was married to'],
    fixes: ['bartered it for', 'bribed it with', 'buried it in', 'distracted it with', 'filled it with', 'lured it out with', 'pelted it with', 'taught it to juggle'],
    days: list('Monday Tuesday Wednesday Thursday Friday Saturday Sunday'),
    ends: ['dated', 'eloped with', 'napped in', 'proposed to', 'sued', 'waltzed with', 'was stuck in', 'yelled at'],
  };
  return {
    words,
    bits: 128,   // what one story is good for, at the least
    lines: [     // {a x}: with a or an before it, {many x}: more than one of it, {they}: she or he, as the name is. A place that stands twice is one choice
      '{name} the {mood} {job} {got} {a look} {thing} in {place}',
      'It {quirk} {many some} and {bond} {a temper} {animal}',
      'So {they} {fix} {other} {many more}',
      'By {day} the {animal} was {a new} {trade} and {name} {end} {a last}',
    ],
    // the lists that each choice is made from. once: choices with the same one are never the same word, in all of the text
    choices: {
      name: { from: ['she', 'he'], once: 'name' }, mood: { from: ['moods'], once: 'look' }, job: { from: ['jobs'], once: 'job' }, got: { from: ['got'] }, look: { from: ['looks', 'moods'], once: 'look' }, thing: { from: ['things'], once: 'thing' }, place: { from: ['places'], once: 'place' },
      quirk: { from: ['quirks'] }, some: { from: ['things'], once: 'thing' }, bond: { from: ['bonds'] }, temper: { from: ['moods'], once: 'look' }, animal: { from: ['animals'], once: 'animal' },
      fix: { from: ['fixes'] }, other: { from: ['looks', 'moods'], once: 'look' }, more: { from: ['things'], once: 'thing' },
      day: { from: ['days'] }, new: { from: ['moods'], once: 'look' }, trade: { from: ['jobs'], once: 'job' }, end: { from: ['ends'] }, last: { from: ['things'], once: 'thing' },
    },
  };
})();
