/* parts.js: what an avatar is made of (task 27). Tables only, nothing is drawn here: the page, the round screen, the random maker and the device all read this one list.
   An avatar is { sex, hair: { s: which style, c: which color, size: 0..1, len: 0..1 }, ... }: every slider goes from 0 to 1 and .5 is how it is drawn. */
(() => {
  'use strict';
  const COLORS = {
    skin: ['#F9DCC4', '#F3C9A5', '#E8B088', '#D9966B', '#C17F55', '#A06540', '#7E4B2E', '#5C3522', '#3F2419', '#A9BBDD', '#8FB8DE', '#9CCB9A', '#C7A6E0', '#F2A7B8', '#1C2840'],
    hair: ['#1C2840', '#17130F', '#3B2417', '#5E3A21', '#8A5A2F', '#B98242', '#E2B866', '#F3DFA6', '#B5482A', '#D9693B', '#8C8F98', '#DCDFE6', '#E86FA0', '#7C5CD6', '#2F8FD8', '#2FA58A', '#A9BBDD'],
    eyes: ['#1C2840', '#3E2A1C', '#6B4423', '#A8752E', '#5B7F3A', '#2F9E77', '#3A86D1', '#7FB4E6', '#7A5CC9', '#7C8794', '#C2415B', '#E0A21B'],
    lips: ['', '#C2415B', '#E0607E', '#F08FA6', '#8E2F3F', '#B5563C', '#7C5CD6', '#1C2840'],
    wear: ['#1C2840', '#A9BBDD', '#F4F6FB', '#30343D', '#8C939F', '#3D63B8', '#4FA3E0', '#2FA58A', '#5E8C4A', '#A9C25D', '#F2C53D', '#EE8A3C', '#D9483B', '#8E2F3F', '#E86FA0', '#F5B5C8', '#7C5CD6', '#C2A6EA', '#8A5A2F', '#D9B98A'],
  };
  COLORS.hands = ['', ...COLORS.wear];   // the first one: his skin, or the color such a glove usually has
  const GLOVES = { 'Mittens': '#D9483B', 'White gloves': '#F4F6FB', 'Boxing gloves': '#D9483B', 'Robot': '#8C939F', 'Hooks': '#8C939F' };
  const STYLE = 'style', COLOR = 'color', TRIM = 'trim';   // trim: a second color, for stripes, bands, badges and laces; the first one means: choose it to go with the color
  // attrs: what can be changed about it, in this order; view: what the camera looks at: [middle, how much of him is seen (his head's radius is 1)]
  const PARTS = [   // new styles only ever go at the end of a list: a code counts from the first
    { id: 'body', name: 'Body', view: ['all'], pal: 'skin', colorName: 'Skin', attrs: [STYLE, 'height', 'build', COLOR], styles: ['Man', 'Woman'] },
    { id: 'face', name: 'Face', view: ['head', 1.75], attrs: [STYLE, 'size'], styles: ['Round', 'Oval', 'Long', 'Square', 'Wide', 'Pointed', 'Full'] },
    { id: 'hair', name: 'Hair', view: ['hair', 2.35], pal: 'hair', attrs: [STYLE, 'len', 'size', COLOR],
      styles: ['Windblown', 'Short', 'Buzz cut', 'Side part', 'Quiff', 'Spikes', 'Curls', 'Afro', 'Mohawk', 'Bowl', 'Bob', 'Long', 'Long waves', 'Ponytail', 'High bun', 'Pigtails', 'Braids', 'Dreadlocks', 'Space buns', 'Bald', 'Top knot', 'Mullet', 'Side tail', 'Half up', 'Shaved sides', 'Cornrows', 'Long with bangs', 'Short waves'] },
    { id: 'eyes', name: 'Eyes', view: ['head', 1.45], pal: 'eyes', attrs: [STYLE, 'size', 'apart', COLOR], styles: ['Rings', 'Round', 'Big', 'Almond', 'Lashes', 'Sleepy', 'Dots', 'Smiling', 'Cat', 'Stars', 'Wink', 'Hearts', 'Swirls', 'Buttons', 'Angry'] },
    { id: 'brows', name: 'Eyebrows', view: ['head', 1.45], pal: 'hair', attrs: [STYLE, 'size', COLOR], styles: ['Soft', 'Straight', 'Arched', 'Bushy', 'Thin', 'Cross', 'Worried', 'One brow', 'None'] },
    { id: 'nose', name: 'Nose', view: ['head', 1.45], attrs: [STYLE, 'size'], styles: ['Button', 'Side line', 'Triangle', 'Long', 'Wide', 'Big and round', 'Hook', 'Turned up', 'Dots', 'None', 'Clown', 'Cat'] },
    { id: 'mouth', name: 'Mouth', view: ['head', 1.45], pal: 'lips', attrs: [STYLE, 'size', COLOR], styles: ['Smile', 'Grin', 'Laugh', 'Smirk', 'Straight', 'Full lips', 'Small', 'Tongue out', 'Surprised', 'Sad', 'Gap tooth', 'Whistle', 'Wavy', 'Big teeth', 'Fangs'] },
    { id: 'beard', name: 'Beard', view: ['head', 1.6], pal: 'hair', attrs: [STYLE, 'len', COLOR], styles: ['None', 'Stubble', 'Mustache', 'Handlebar', 'Goatee', 'Full beard', 'Long beard', 'Sideburns', 'Chin strap', 'Soul patch'] },
    { id: 'marks', name: 'Cheeks', late: 1, view: ['head', 1.45], pal: 'wear', attrs: [STYLE, 'size', COLOR], styles: ['None', 'Blush', 'Freckles', 'Beauty spot', 'War paint', 'Plaster', 'Stars', 'Whiskers', 'Tear'] },
    { id: 'ears', name: 'Ears', view: ['head', 1.6], attrs: [STYLE, 'size'], styles: ['Round', 'Pointed', 'Earrings', 'Hoops'] },
    { id: 'glasses', name: 'Glasses', view: ['head', 1.5], pal: 'wear', attrs: [STYLE, 'size', COLOR], styles: ['None', 'Round', 'Square', 'Sunglasses', 'Cat eye', 'Half moon', 'Monocle', 'Stars', 'Visor', 'Hearts', 'Ski goggles', 'Eye patch'] },
    { id: 'phones', name: 'Headphones', view: ['head', 1.9], pal: 'wear', attrs: [STYLE, 'size', COLOR], styles: ['None', 'Big round', 'Square', 'Small', 'Ear buds', 'With a wire', 'With a mic', 'Cat ears'] },
    { id: 'hat', name: 'Hat', view: ['hat', 2.45], pal: 'wear', attrs: [STYLE, 'size', COLOR, TRIM], styles: ['None', 'Baseball cap', 'Cap backwards', 'Knitted', 'Top hat', 'Fedora', 'Cowboy', 'Straw hat', 'Bucket hat', 'Beret', 'Crown', 'Party hat', 'Wizard', 'Headband', 'Hard hat', 'Chef', 'Captain', 'Bunny ears', 'Flowers', 'Propeller', 'Halo', 'Winter hat', 'Horns', 'Helmet'] },
    { id: 'shirt', name: 'Shirt', view: ['chest', 2.2], pal: 'wear', attrs: [STYLE, 'size', 'sleeve', COLOR, TRIM],
      styles: ['T-shirt', 'Long sleeves', 'Buttoned', 'Jacket', 'Hoodie', 'Tank top', 'Stripes', 'Dress', 'Karate suit', 'Sweater', 'Jersey', 'Overalls', 'Dots', 'Heart', 'Star', 'Vest', 'Checked', 'Rainbow'] },
    { id: 'neck', name: 'Neck', view: ['chest', 1.6], pal: 'wear', attrs: [STYLE, 'size', COLOR], styles: ['None', 'Bow tie', 'Tie', 'Scarf', 'Necklace', 'Medal', 'Bandana', 'Cape', 'Flowers', 'Pearls'] },
    { id: 'hands', name: 'Hands', late: 2, view: ['hands', 2.05], pal: 'hands', attrs: [STYLE, 'size', COLOR],
      styles: ['Plain', 'Cartoon', 'Open', 'Fists', 'Thumbs up', 'Peace', 'Horns', 'Soft', 'Mittens', 'White gloves', 'Boxing gloves', 'Paws', 'Claws', 'Robot', 'Hooks'] },
    { id: 'pants', name: 'Pants', view: ['legs', 2], pal: 'wear', attrs: [STYLE, 'size', 'len', COLOR, TRIM], styles: ['Jeans', 'Joggers', 'Wide', 'Flared', 'Shorts', 'Tights', 'Skirt', 'Long skirt', 'Striped side', 'Cargo', 'Ripped', 'Kilt', 'Tutu', 'Checked'] },
    { id: 'shoes', name: 'Shoes', view: ['feet', 1.3], pal: 'wear', attrs: [STYLE, 'size', COLOR, TRIM], styles: ['Sneakers', 'High tops', 'Boots', 'Tall boots', 'Dress shoes', 'Heels', 'Sandals', 'Roller skates', 'Slippers', 'Barefoot', 'Cowboy boots', 'Flippers', 'Ballet shoes', 'Bunny slippers'] },
    { id: 'hold', name: 'In the hand', late: 1, view: ['all'], pal: 'wear', attrs: [STYLE, 'size', COLOR], styles: ['None', 'Balloon', 'Microphone', 'Flower', 'Marble', 'Magic wand', 'Flag', 'Umbrella', 'Ice cream'] },
  ];
  const ATTR = { style: 'Style', size: 'Size', height: 'Height', build: 'Build', len: 'Length', apart: 'Apart', sleeve: 'Sleeves', color: 'Color', trim: 'Trim' };
  const ENDS = { size: ['small', 'big'], height: ['short', 'tall'], build: ['slim', 'broad'], len: ['short', 'long'], apart: ['close', 'apart'], sleeve: ['short', 'long'] };
  const part = id => PARTS.find(p => p.id === id), of = (id, name) => part(id).styles.indexOf(name);
  const sliders = p => p.attrs.filter(a => a !== STYLE && a !== COLOR && a !== TRIM), palette = (p, attr) => attr === TRIM ? ['', ...COLORS.wear] : COLORS[p.pal];

  /* Jonemo himself, and what a man and a woman start from: whoever changes from one to the other keeps everything they chose themselves */
  const col = (pal, hex) => COLORS[pal].indexOf(hex), set = (id, style, c, more) => ({ s: Math.max(0, of(id, style)), ...(part(id).pal ? { c: Math.max(0, c) } : {}), ...(part(id).attrs.includes(TRIM) ? { t: 0 } : {}), ...Object.fromEntries(sliders(part(id)).map(a => [a, .5])), ...more });
  const MAN = () => ({
    body: set('body', 'Man', 2), face: set('face', 'Round'), hair: set('hair', 'Windblown', 0), eyes: set('eyes', 'Rings', 0), brows: set('brows', 'Soft', 0), nose: set('nose', 'Button'), mouth: set('mouth', 'Smile', 0), beard: set('beard', 'None', 0),
    ears: set('ears', 'Round'), glasses: set('glasses', 'None', 0), phones: set('phones', 'Big round', col('wear', '#D9483B')), hat: set('hat', 'None', col('wear', '#D9483B')), shirt: set('shirt', 'T-shirt', col('wear', '#F4F6FB')), neck: set('neck', 'Bow tie', 0), pants: set('pants', 'Jeans', col('wear', '#3D63B8')), shoes: set('shoes', 'Sneakers', col('wear', '#D9483B')), marks: set('marks', 'None', col('wear', '#E86FA0')), hold: set('hold', 'None', col('wear', '#D9483B')), hands: set('hands', 'Plain', 0),
  });
  const WOMAN = () => ({ ...MAN(), body: set('body', 'Woman', 2), face: set('face', 'Oval'), hair: set('hair', 'Ponytail', 0), eyes: set('eyes', 'Lashes', 0), brows: set('brows', 'Arched', 0), mouth: set('mouth', 'Smile', 1) });
  const copy = a => JSON.parse(JSON.stringify(a));
  function change(av, id, attr, v) {   // answers a new avatar with that one thing changed
    const a = copy(av); if (attr === STYLE) attr = 's'; if (attr === COLOR) attr = 'c'; if (attr === TRIM) attr = 't';
    if (id === 'body' && attr === 's' && v !== a.body.s) { const was = a.body.s ? WOMAN() : MAN(), now = v ? WOMAN() : MAN(); for (const p of PARTS) if (p.id !== 'body' && JSON.stringify(a[p.id]) === JSON.stringify(was[p.id])) a[p.id] = now[p.id]; }
    if (id === 'hair' && attr === 'c') { for (const k of ['brows', 'beard']) if (a[k].c === a.hair.c) a[k].c = v; }   // his eyebrows and beard go along, unless they have a color of their own
    a[id][attr] = v; return a;
  }

  /* An avatar out of a number: the same number is always the same person */
  function dice(seed) { let a = (seed * 2654435761) >>> 0 || 1; return () => { a = a + 0x6D2B79F5 | 0; let q = Math.imul(a ^ a >>> 15, 1 | a); q = q + Math.imul(q ^ q >>> 7, 61 | q) ^ q; return ((q ^ q >>> 14) >>> 0) / 4294967296; }; }
  function random(seed) {
    const d = dice(seed), av = {}, any = n => Math.floor(d() * n), near = (w = .3) => Math.max(0, Math.min(1, .5 + (d() + d() - 1) * w)), one = l => l[any(l.length)], woman = d() < .5;
    for (const p of PARTS) { if (p.late === 2) continue; av[p.id] = { s: any(p.styles.length) }; if (p.pal) av[p.id].c = any(COLORS[p.pal].length); for (const a of sliders(p)) av[p.id][a] = near(.45); if (p.attrs.includes(TRIM)) av[p.id].t = d() < .55 ? 0 : 1 + any(COLORS.wear.length); }
    const pick = (id, ...names) => { av[id].s = of(id, one(names)); }, none = (id, chance) => { if (d() < chance) av[id].s = of(id, 'None'); };
    av.body.s = woman ? 1 : 0; av.body.height = near(.5); av.body.c = d() < .93 ? any(9) : 9 + any(6);
    if (d() < .8) woman ? pick('hair', 'Bob', 'Long', 'Long waves', 'Ponytail', 'High bun', 'Pigtails', 'Braids', 'Space buns', 'Curls', 'Afro', 'Side part', 'Dreadlocks', 'Top knot', 'Side tail', 'Half up', 'Long with bangs', 'Short waves') : pick('hair', 'Windblown', 'Short', 'Buzz cut', 'Side part', 'Quiff', 'Spikes', 'Curls', 'Afro', 'Mohawk', 'Bowl', 'Dreadlocks', 'Bald', 'Mullet', 'Shaved sides', 'Cornrows', 'Top knot', 'Short waves');
    av.hair.c = d() < .8 ? any(12) : 12 + any(5); av.brows.c = av.beard.c = av.hair.c; none('brows', .02); if (av.brows.s === of('brows', 'None') && d() < .8) pick('brows', 'Soft', 'Straight');
    none('beard', woman ? 1 : .55); if (!woman) pick('ears', 'Round', 'Round', 'Pointed'); if (av.ears.s === 1 && d() < .7) av.ears.s = 0;
    if (woman && d() < .6) pick('eyes', 'Lashes', 'Almond', 'Big', 'Cat'); av.mouth.c = woman ? any(6) : d() < .85 ? 0 : any(4); if (d() < .6) pick('mouth', 'Smile', 'Grin', 'Laugh', 'Smirk');
    none('nose', .5); if (av.nose.s === of('nose', 'None')) pick('nose', 'Button', 'Side line', 'Triangle');
    none('glasses', .7); none('marks', .68); none('hold', .78); none('phones', .5); none('hat', .55); none('neck', .55);
    if (!woman) { if (av.shirt.s === of('shirt', 'Dress')) pick('shirt', 'T-shirt', 'Jacket'); if (/kirt|Tutu/.test(part('pants').styles[av.pants.s])) pick('pants', 'Jeans', 'Shorts'); if (av.shoes.s === of('shoes', 'Heels')) pick('shoes', 'Sneakers', 'Boots'); }
    av.hands = { s: d() < .5 ? of('hands', one(['Plain', 'Cartoon'])) : any(part('hands').styles.length), c: d() < .8 ? 0 : 1 + any(COLORS.wear.length), size: near(.45) };
    if (av.pants.c === av.shirt.c) av.pants.c = (av.shirt.c + 3) % COLORS.wear.length;
    return av;
  }

  /* An avatar as a short word, to copy and to keep: two letters a value, in the order of the list above */
  const ABC = 'ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnpqrstuvwxyz23456789';   // no I, l, O, o, 0 or 1
  const list = l => l.flatMap(p => [[p.id, 's'], ...(p.pal ? [[p.id, 'c']] : []), ...sliders(p).map(a => [p.id, a])]), fields = [...list(PARTS.filter(p => !p.late)), ...list(PARTS.filter(p => p.late === 1)), ...PARTS.filter(p => p.attrs.includes(TRIM)).map(p => [p.id, 't']), ...list(PARTS.filter(p => p.late === 2))];   // new things only ever go at the end, so that an older code still says the same person
  const isSlider = k => k.length > 1;
  const code = av => 'A' + fields.map(([id, k]) => ABC[Math.max(0, Math.min(ABC.length - 1, isSlider(k) ? Math.round(av[id][k] * 50) : av[id][k]))]).join('');
  function read(text) {
    const t = String(text || '').trim(); const least = 1 + list(PARTS.filter(p => !p.late)).length; if (t[0] !== 'A' || t.length < least || t.length > fields.length + 1) return null; const av = MAN();
    for (let i = 0; i < t.length - 1; i++) { const [id, k] = fields[i], n = ABC.indexOf(t[i + 1]), p = part(id); if (n < 0 || (k === 's' && n >= p.styles.length) || (k === 'c' && n >= COLORS[p.pal].length) || (k === 't' && n > COLORS.wear.length) || (isSlider(k) && n > 50)) return null; av[id][k] = isSlider(k) ? n / 50 : n; }
    return av;
  }
  const hand = av => COLORS.hands[av.hands.c] || GLOVES[part('hands').styles[av.hands.s]] || COLORS.skin[av.body.c];
  window.AVATAR_PARTS = { PARTS, COLORS, ATTR, ENDS, part, of, sliders, palette, auto: (av, id, attr) => attr === TRIM ? window.AVATAR_DRAW.other(COLORS[part(id).pal][av[id].c]) : id === 'hands' ? hand(av) : COLORS.skin[av.body.c], hand, trim: (av, id) => av[id].t ? COLORS.wear[av[id].t - 1] : null, MAN, WOMAN, copy, change, random, dice, code, read, color: (av, id) => COLORS[part(id).pal][av[id].c], style: (av, id) => part(id).styles[av[id].s] };
})();
