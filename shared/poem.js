/* poem.js: the rhyming poem that a new wallet can be made from in place of a story (shared/story.js), for the web app and Jonemo alike: all of its words.
   The web app reads this file (js/poem.js); for Jonemo tools/poem_data.mjs makes core/poem_data.h of it (core/poem.c).
   A poem is pairs of lines whose last words rhyme. Every word and every shape of a line is one choice, made with the device's own secure random numbers, and only the choices
   count: pairs are added until there are enough of them. A seed comes only from the text, so a change here never changes a wallet that is there already.
   No word here is on the BIP39 list. Words that belong together stand apart by a comma; names: who opens a poem, and what rhymes on the name; things: what rhymes, a family a line. */
window.SHARED_POEM = (() => {
  'use strict';
  const list = t => t.split(',').map(w => w.trim().replace(/\s+/g, ' ')).filter(Boolean), families = t => t.trim().split('\n').map(list);
  return {
    animals: list(`owl, swan, lamb, bear, cow, sheep, penguin, rooster, camel, koala, otter, beaver, robin, peacock, flamingo, llama, puffin, toucan, heron, stork,
      sparrow, finch, duckling, walrus, seal, porcupine, chipmunk, badger, moose, reindeer, bison, alpaca, ram, gerbil, ferret, crab, bumblebee, caterpillar,
      snail, chameleon, meerkat, lemur, sloth, hippo, rhino, cheetah, koala bear, grizzly bear, cockatoo, parakeet, canary, woodpecker, magpie`),
    intros: list(`meet, here comes, look out for, hooray for, we cheer for, a rhyme for, cheers for, here is`),
    verbs: list(`sees, finds, draws, paints, spots, loves, likes, sketches, admires, notices, remembers, dreams of, sings of, laughs at, points at, looks at, smiles at,
      waves at, thinks of, wants, shows us, hugs, picks, waits for, looks for, searches for, hopes for, wishes for, cheers for, imagines, describes, praises,
      greets, visits, watches, meets, names, counts, discovers, pictures, follows`),
    she: list(`Emma, Olivia, Mia, Ava, Nora, Lucy, Ella, Anna, Kate, Amy, Maria, Clara, Laura, Julia, Nina, Hannah, Emily, Charlotte, Alice, Jane, Lisa, Helen, Irene,
      Linda, Paula, Tina, Martha, Susan, Fiona, Vera, Diana, Jessica, Amelia, Carol`),
    he: list(`Noah, Liam, Ethan, Leo, Adam, David, Daniel, Ben, Sam, Tom, Oscar, Felix, Hugo, Luke, Harry, James, William, Charlie, Andrew, Robert, Jacob, Henry,
      Oliver, Thomas, Peter, Paul, Simon, Martin, Arthur, George, Edward, Joel, Kevin, Nathan, Owen, Ryan, Toby, Vincent, Walter, Julian, Gabriel, Alex,
      Jonah, Isaac, Craig, Dave, Michael, Ted`),
    starts: list(`at noon, at last, by noon, at the fair, on Sunday, at dusk, on Monday, on Tuesday, on Friday, on Saturday, in June, in May, in July, at supper,
      on the porch, yesterday, on Thursday, on Wednesday, in the woods, in the evening, last week`),
    joiners: list(`while, as, and, but, so, till, and so, but as, and as, and yet`),
    feelings: list(`big, shiny, lovely, new, sleepy, friendly, jolly, quiet, cheerful, dreamy, sparkly, fluffy, bouncy, fuzzy, snowy, rosy, frosty, tidy, comfy, toasty,
      twinkly, neat, glossy, tall, dainty, sturdy, wobbly, squeaky, glowing, glittery, misty, breezy, chirpy, peppy, zippy, jumpy, wiggly, mighty, fair,
      nimble, playful, starry, rainy, cloudy, windy, icy, chilly, snug, curly, wavy, bumpy, shaggy, lively, sleek, polished, painted, faithful, chatty,
      bashful, tender, cheeky, dashing, jazzy, snazzy, nifty, groovy, careful`),
    colors: list(`red, white, golden, purple, spotted, striped`),
    relatives: list(`teacher, grandma, grandpa, auntie, tutor, nanny`),
    describe: list(`adorable, airy, angelic, animated, aromatic, baggy, balmy, beaded, beaming, beautiful, big, blissful, blond, bouncy, breezy, brilliant, bulky, bumpy,
      bushy, bustling, carved, charming, cheerful, chipper, choppy, chunky, circular, classic, cloudy, cold, comfy, compact, cracked, creamy, creative,
      crowded, crumpled, crystalline, cuddly, curly, curved, curvy, dainty, dark, dashing, dazzling, delicate, delighted, dreamy, drowsy, durable, dusty,
      elaborate, elastic, enchanted, engraved, enormous, excited, fabulous, faded, faithful, fantastic, fast, fearless, feathered, festive, fierce, flawless,
      floral, fluffy, flying, foggy, fragrant, friendly, frisky, frosty, furry, fuzzy, ghostly, gigantic, glassy, gleaming, glistening, glittering, glorious,
      glowing, gooey, gorgeous, graceful, gracious, grassy, gritty, groovy, gummy, handy, hardy, hearty, heated, heavenly, hefty, hilly, hot, husky, icy,
      inflatable, invisible, jagged, joyful, kindly, knotted, lacy, lasting, leafy, lively, lovely, luminous, luxurious, magnetic, magnificent, majestic,
      matching, memorable, metallic, mighty, mild, milky, modest, muddy, mysterious, neat, new, nimble, nocturnal, nomadic, nutty, obedient, padded,
      painless, painted, pale, peaceful, peachy, pearly, petite, playful, pleasing, polished, polite, portable, powdery, pristine, puffy, quiet, quilted,
      quirky, radiant, refreshing, relaxed, restful, ripe, rocky, rosy, rounded, ruffled, rugged, rustic, rusty, salty, sandy, scattered, scented, scratchy,
      serene, shaded, shadowy, shady, shaggy, shining, shiny, silky, sleepy, sleeved, slippery, smiling, snowy, soapy, soaring, soggy, spacious, sparkling,
      sparkly, speckled, spectacular, speedy, spicy, spiky, splendid, spooky, spotless, spotty, squeaky, squishy, starry, steady, steamy, sticky, stony,
      stormy, striped, studded, stuffy, stunning, sturdy, stylish, superb, swampy, talented, tall, tame, teeny, tender, terrific, thick, thin, tiled,
      timeless, tranquil, transparent, tremendous, triumphant, tufted, twisted, twisty, verdant, wacky, washed, watchful, watery, wavy, waxy, winding, windy,
      wintry, witty, wobbly, wonderful, wooded, wooden, woody, woven, wrapped, youthful`),
    plain_colors: list(`red, blue, green, yellow, pink, purple, orange, brown, black, white, golden, silver`),
    actions: list(`sees, paints, admires, looks at, thinks of, shows us, hugs, picks, reads about, hears about, looks for, cheers for, imagines, praises, greets, watches,
      meets, counts, photographs, chases, chooses, shows, leads, steers, rows, buys, hides, combs, polishes, rinses, wipes, tickles, cuddles, tames, traces,
      weighs, inspects, examines, studies, explores, smells, hears, wakes, tucks, rocks, hums, whistles, serenades, cheers, sculpts, invents, mends,
      restores, knits, sews, weaves, reaches, shelters, cherishes, adores, treasures, celebrates, adopts, plants, strums, nudges, pats, strokes, taps,
      touches, charts, maps, locates, trails, glimpses, doodles, sprinkles, splashes, brightens, grooms, harnesses, herds, shepherds, coaxes, amuses,
      delights, entertains, surprises, impresses, pleases, applauds`),
    names: [{ name: 'Ted', she: false, rhymes: list('bed, sled, thread') },
      { name: 'Jane', she: true, rhymes: list('plane, chain, lane, cane') },
      { name: 'Paul', she: false, rhymes: list('hall, shawl, mall, stall') },
      { name: 'Sam', she: false, rhymes: list('lamb, clam, ram, dam, tram, yam, pram, ham') }],
    things: families(`
      abalones, pepperonis
      aerodromes, combs, domes, gnomes, velodromes
      alligators, calculators, gators, generators, graters, incinerators, radiators, ventilators
      aloes, banjos, bongos, bungalows, chateaus, crows, gizmos, grottos, mistletoes, patios, piccolos, pistachios, rhinos, willows
      antelopes, cantaloupes, gyroscopes, microscopes, periscopes, ropes, slopes, telescopes
      arcades, barricades, braids, brocades, jades, marinades, marmalades, shades, spades
      arks, barks, larks, sharks
      armadillos, pillows
      artichokes, cloaks
      ashes, sashes
      automobiles, eels, keels, peels, seals
      avenues, cashews, cockatoos, cuckoos, fondues, pews, screws, shampoos, statues, tutus
      baboons, balloons, bassoons, cartoons, cocoons, lagoons, pontoons, prunes, saloons
      rags, stags
      baguettes, cassettes, clarinets, cornets, coronets, jets, rosettes
      bakes, brakes, drakes, quakes, rakes
      halls, malls, shawls, stalls
      bandanas, cabanas
      banks, planks
      barns, yarns
      bats, mats, rats, thermostats, vats
      bays, bouquets, cafes, chalets, fillets, jays, rays
      beads, centipedes, steeds, tweeds
      beakers, sneakers, speakers
      canteens, figurines, limousines, magazines, ravines, sardines, submarines, tambourines, tangerines, trampolines
      beds, sleds, threads
      bees, manatees, peas, wallabies
      bells, carousels, citadels, gazelles, motels, wells
      bibs, cribs
      binders, grinders
      bins, chins, fins, mandolins, pins, tins
      birches, churches, perches
      bites, meteorites, satellites
      blazers, lasers
      blenders, fenders
      blimps, chimps
      blocks, docks, peacocks, rocks, smocks, woks
      blouses, houses
      boars, centaurs, drawers, oars, shores, sycamores
      coats, moats, throats
      bolts, colts
      bonitos, burritos
      brooks, hooks, nooks
      boomerangs, fangs, mustangs
      boots, flutes, newts, parachutes
      bowls, casseroles, foals, moles, scrolls, tadpoles
      braces, laces
      breams, streams
      looms, plumes
      buds, spuds
      bugs, jugs, mugs, pugs, tugs
      bumpers, jumpers
      bumps, pumps, stumps
      bunks, skunks, trunks
      bunnies, moneys
      burrows, furrows
      gables, sables
      cabs, crabs, tabs
      camcorders, recorders
      campers, hampers
      canaries, cranberries, fairies, monasteries, mulberries, prairies, raspberries
      candles, handles, sandals
      canes, chains, lanes, planes
      capes, shapes
      caps, flaps, maps, straps, taps
      caravans, catamarans, flans, pans, sedans
      carnations, crustaceans, dalmatians, duplications, inhalations, stations
      darts, tarts
      casks, flasks
      cauliflowers, showers
      caverns, taverns
      cedars, feeders
      mares, snares
      chandeliers, gears, reindeers, spears
      crests, vests
      chimes, dimes, limes
      chimpanzees, pansies
      chinchillas, villas
      clams, dams, hams, lambs, rams, trams, yams
      macaws, paws, saws, straws
      clippers, dippers, flippers, slippers, zippers
      clovers, rovers
      cloves, coves, groves
      cubs, shrubs, subs, tubs
      coasters, posters, toasters
      cobs, kebabs, knobs
      collies, dollies, hollies, trolleys
      computers, scooters
      cones, cyclones, drones, scones, telephones, trombones
      coolers, rulers
      coops, hoops, scoops
      corks, storks
      cots, dots, pots, yachts
      crates, slates
      crayons, pylons
      crocodiles, tiles
      crumbs, plums
      cuffs, muffs
      curls, pearls
      cutters, gutters, shutters
      daffodils, dills, grills, mills, quills, sills
      fawns, prawns
      dens, glens, wrens
      dingos, flamingos
      doodles, poodles
      kegs, nutmegs, pegs
      feathers, heathers
      figs, jigs, twigs, wigs
      pies, ties
      photographs, telegraphs
      gliders, sliders
      gulls, hulls
      haddocks, paddocks
      harps, tarps
      hatches, latches, thatches
      hedges, ledges, wedges
      hoses, roses
      hounds, mounds
      hyenas, marinas
      impalas, koalas
      kettles, nettles
      kilts, quilts, stilts
      kings, slings, strings
      mitts, pits
      lemurs, streamers
      lilacs, sacks, shacks, tacks, yaks
      lockers, rockers
      lollipops, mops
      minks, rinks, sinks
      nails, pails, quails, snails, trails, veils
      nickels, pickles
      octopuses, platypuses
      parakeets, sheets
      pines, shrines, spines, twines, valentines, vines
      pockets, sockets
      pods, rods
      sailors, trailers
      snouts, spouts, sprouts
      sombreros, sparrows
      thistles, whistles`),
  };
})();
