/* What he wears, drawn in thin round lines like his brows and mouth (Ofir 2026-12-26 04:45: curvy; 04:56: 'everything should be stroke-like'). Every shape
   is filled with the page's own colour, so that it hides what is behind it, and has a line of the ink round it.
   Half a shape each, from his neck, in units of shared/styles.js clothes.px, down being more. A path (M start, C curve) becomes the plain points
   the app and the puck already draw. `node suit.js` prints the layers to paste into shared/styles.js. */
const path=(d,n=9)=>{const v=d.match(/[MCL]|-?[\d.]+/g);let i=0,p=[],c;while(i<v.length){const k=v[i++],r=()=>[+v[i++],+v[i++]];if(k==='M'||k==='L'){c=r();p.push(c)}else{const a=r(),b=r(),e=r();for(let q=1;q<=n;q++){const t=q/n,u=1-t;p.push([0,1].map(j=>+(u*u*u*c[j]+3*u*u*t*a[j]+3*u*t*t*b[j]+t*t*t*e[j]).toFixed(2)))}c=e}}return p};
const L=(part,kind,form,tone,d,more={})=>({part,kind,form,tone,...more,pts:typeof d==='string'?path(d):d});
const ear=(d,n)=>path(d,n).map(p=>[...p,0]);   // measured from between his eyes, in radii of an eye
const LINE=.17;   // every line here, in radii of an eye
module.exports=[
 // the jacket is a part of its own and comes off whole: its body, lapels, seams and button
 L('jacket','fill','pair','page','M1.75,.3 C2.3,.7 3.2,.42 4.05,.88 C5.05,1.4 5.35,2.2 5.45,4.3 L0,4.45 L0,3.75 C1.2,2.9 1.75,1.7 1.75,.3',{edge:'ink'}),
 L('jacket','line','pair','ink','M3.95,2.5 C3.7,3 3.7,3.8 3.8,4.4',{w:LINE,unit:'eye'}),
 L('tie','fill','whole','page','M0,1 C.18,1 .22,1.1 .25,1.3 C.32,1.9 .52,2.4 .52,2.75 C.5,3.05 .2,3.3 0,3.4',{edge:'ink'}),
 L('tie','fill','whole','page','M0,.4 C.3,.38 .58,.42 .53,.7 C.48,1 .34,1.2 0,1.2',{edge:'ink'}),
 // no shirt front, just a collar (Ofir 04:57): the line behind his neck joins its two wings, or it reads as a bow tie. It keeps the shirt's key
 L('shirt','line','one','ink','M-1,-.22 C-.6,-.52 .6,-.52 1,-.22',{w:LINE,unit:'eye'}),
 L('shirt','fill','pair','page','M0,.52 C.36,.46 .78,.24 .96,-.18 C1,-.28 1.1,-.28 1.15,-.18 C1.28,.04 1.38,.3 1.36,.52 C1.32,.82 1.26,1.08 1.18,1.32 C1.13,1.46 1.02,1.46 .92,1.36 C.62,1.08 .3,.76 0,.52',{edge:'ink'}),
 L('jacket','fill','pair','page','M1.42,-.1 C1.95,0 2.42,.5 2.36,.92 C2.3,1.24 1.98,1.12 1.96,1.32 C2,1.5 2.72,1.3 2.66,1.76 C2.55,2.5 1.3,3.4 0,3.95 L0,3.4 C.85,2.7 1.5,1.4 1.42,-.1',{edge:'ink'}),
 L('jacket','dots','one','ink',[[.42,4.12]],{w:.3}),
 // his ears (Ofir 04:47, 04:57): round cups and a slim band; of the earphones and earbuds only what stays outside the ear, no tip
 L('headphones','curve','one','ink',[[3.02,-.6,0],[3.12,.55,2],[2.55,-.55,2],[1.1,-1.18,2],[-1.1,-1.18,2],[-2.55,-.55,2],[-3.12,.55,2],[-3.02,-.6,0]],{edge:'page',unit:'eye',w:LINE}),
 L('headphones','fill','pair','page',ear('M3.05,-.86 C3.5,-.86 3.76,-.4 3.76,.16 C3.76,.72 3.5,1.18 3.05,1.18 C2.6,1.18 2.36,.72 2.36,.16 C2.36,-.4 2.6,-.86 3.05,-.86'),{edge:'ink',unit:'eye'}),
 L('earphones','curve','pair','ink',[[2.92,.6,0],[2.92,1.7,0],[1.2,1.07,1],[.19,1.64,1],[0,2.14,1]],{edge:'page',unit:'eye',w:LINE}),
 L('earphones','curve','one','ink',[[0,2.14,1],[0,2.58,1],[.44,2.58,1],[.35,3.02,1]],{edge:'page',unit:'eye',w:LINE}),
 L('earphones','fill','pair','page',ear('M2.73,-.48 C2.94,-.48 3.11,-.31 3.11,-.1 L3.11,.55 C3.11,.81 2.73,.81 2.73,.55 L2.73,.28 C2.52,.28 2.35,.11 2.35,-.1 C2.35,-.31 2.52,-.48 2.73,-.48'),{edge:'ink',unit:'eye'}),
 // a round head and a straight stem, as thick at the top as at its round end (Ofir 04:58)
 L('earbuds','fill','pair','page',ear('M2.73,-.48 C2.94,-.48 3.11,-.31 3.11,-.1 L3.11,1.1 C3.11,1.36 2.73,1.36 2.73,1.1 L2.73,.28 C2.52,.28 2.35,.11 2.35,-.1 C2.35,-.31 2.52,-.48 2.73,-.48'),{edge:'ink',unit:'eye'})
];
if(require.main===module)console.log(module.exports.map(l=>'   '+JSON.stringify(l)).join(',\n'));
