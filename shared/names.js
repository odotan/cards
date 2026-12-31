/* names.js: the names that new wallets get, on the web app and on Jonemo: one plain word for a thing, taken at random, never the same twice in one place. It only tells one wallet from another and has nothing to do with its seed.
   So that nobody takes it for a word of a seed or for a hint, none of them is one of the 2,048 words of BIP39, and none is a person, a place, a brand, a color, or a word about money, safety or how good something is.
   js/circle-many.js and main/ui.c wal_named take from it, tools/names_data.mjs copies it to the puck and stops at a word that breaks this. Letters: 10 at most, so that it fits a circle. */
window.SHARED_NAMES = [
  "Abacus", "Accordion", "Acorn", "Airship", "Armchair", "Artichoke", "Backpack", "Bagel", "Balloon", "Banjo", "Bathtub", "Beanbag", "Beret",
  "Binoculars", "Biplane", "Birdbath", "Birdhouse", "Biscuit", "Blender", "Bobbin", "Bonnet", "Bookmark", "Bookshelf", "Boomerang", "Bowtie",
  "Bracelet", "Bucket", "Buckle", "Button", "Campfire", "Candle", "Cardigan", "Carousel", "Carrot", "Cashew", "Cello", "Chandelier", "Clipboard",
  "Clover", "Colander", "Comb", "Compass", "Confetti", "Cookie", "Corduroy", "Cork", "Corkscrew", "Crate", "Crayon", "Croissant", "Crumpet",
  "Cucumber", "Cupcake", "Custard", "Dandelion", "Domino", "Doorbell", "Doorknob", "Doormat", "Doughnut", "Driftwood", "Dumpling", "Earmuffs",
  "Easel", "Eraser", "Feather", "Fiddle", "Flask", "Flowerpot", "Flute", "Footstool", "Fudge", "Garland", "Gazebo", "Glider", "Goblet", "Gramophone",
  "Granola", "Grapefruit", "Hairbrush", "Hammock", "Harmonica", "Hazelnut", "Hinge", "Hourglass", "Icicle", "Inkwell", "Jigsaw", "Kayak", "Kazoo",
  "Kettle", "Ladle", "Lampshade", "Lantern", "Lawnmower", "Lemonade", "Lighthouse", "Locket", "Lollipop", "Macaroon", "Mailbox", "Melon",
  "Metronome", "Microscope", "Mitten", "Moccasin", "Moped", "Moss", "Mug", "Notebook", "Nougat", "Nutmeg", "Oatmeal", "Omelet", "Origami",
  "Paintbrush", "Pajamas", "Pancake", "Papaya", "Paperclip", "Parachute", "Parsnip", "Pebble", "Pickle", "Pillow", "Pineapple", "Pinecone",
  "Pinwheel", "Pitcher", "Placemat", "Pompom", "Popcorn", "Postcard", "Pretzel", "Propeller", "Puddle", "Pulley", "Quill", "Quilt", "Radish", "Raft",
  "Raincoat", "Raindrop", "Raisin", "Rake", "Rowboat", "Sailboat", "Sandal", "Sandcastle", "Sandwich", "Satchel", "Saucer", "Seashell", "Seesaw",
  "Shampoo", "Shoelace", "Sieve", "Skateboard", "Sleigh", "Slipper", "Smoothie", "Sneaker", "Snorkel", "Snowball", "Snowflake", "Snowshoe",
  "Spatula", "Spool", "Sprinkler", "Stapler", "Stopwatch", "Suitcase", "Sundial", "Sunflower", "Sunhat", "Sweater", "Tablecloth", "Tambourine",
  "Tassel", "Teacup", "Teapot", "Teaspoon", "Telescope", "Thimble", "Thistle", "Tinsel", "Toaster", "Toboggan", "Toffee", "Toothbrush", "Tram",
  "Trampoline", "Treehouse", "Trellis", "Tricycle", "Trolley", "Trowel", "Tugboat", "Tulip", "Turnip", "Typewriter", "Ukulele", "Unicycle", "Waffle",
  "Wardrobe", "Whisk", "Whistle", "Windmill", "Xylophone", "Yogurt", "Zipper", "Zucchini"
];
