/* What he wears, drawn in thin round lines like his brows and mouth (Ofir 2026-12-26 04:45: curvy; 04:56: 'everything should be stroke-like'). Every shape
   is filled with the page's own colour, so that it hides what is behind it, and has a line of the ink round it.
   Half a shape each, from his neck, in units of shared/styles.js clothes.px, down being more. A path (M start, C curve) becomes the plain points
   the app and the puck already draw. `node suit.js` prints the layers to paste into shared/styles.js. */
const path=(d,n=9)=>{const v=d.match(/[MCL]|-?[\d.]+/g);let i=0,p=[],c;while(i<v.length){const k=v[i++],r=()=>[+v[i++],+v[i++]];if(k==='M'||k==='L'){c=r();p.push(c)}else{const a=r(),b=r(),e=r();for(let q=1;q<=n;q++){const t=q/n,u=1-t;p.push([0,1].map(j=>+(u*u*u*c[j]+3*u*u*t*a[j]+3*u*t*t*b[j]+t*t*t*e[j]).toFixed(2)))}c=e}}return p};
const L=(part,kind,form,tone,d,more={})=>({part,kind,form,tone,...more,pts:typeof d==='string'?path(d):d});
const ear=(d,n)=>path(d,n).map(p=>[...p,0]);   // measured from between his eyes, in radii of an eye
const BAND=3.2,TOP=1.2;   // the headphones' band: half its width, and how far over the top of his head
// a tall round cup, its foot a little nearer his face than its top: middle, half width, half height
const cup=(x,y,w,h,lean=.1)=>Array.from({length:40},(_,i)=>{const a=Math.PI*i/20,p=q=>Math.sign(q)*Math.abs(q)**.88,u=w*p(Math.cos(a)),v=h*p(Math.sin(a));return[+(x+u*Math.cos(lean)-v*Math.sin(lean)).toFixed(2),+(y+u*Math.sin(lean)+v*Math.cos(lean)).toFixed(2),0]});
const LINE=.17;   // every line here, in radii of an eye
module.exports=[
 L('tie','fill','whole','page',path('M0,1 C.18,1 .22,1.1 .25,1.3 C.31,1.75 .5,2.1 .5,2.4 C.48,2.65 .2,2.85 0,2.95',14),{edge:'ink'}),
 L('tie','fill','whole','page','M0,.6 C.3,.6 .56,.52 .53,.74 C.48,1 .34,1.2 0,1.2',{edge:'ink'}),
 // no shirt front, just a collar (Ofir 04:57): the line behind his neck joins its two wings, or it reads as a bow tie. The jacket is gone too (Ofir 05:02), so collar and tie are one thing to put on, under the tie's key
 L('tie','line','one','ink','M-1,-.22 C-.6,-.52 .6,-.52 1,-.22',{w:LINE,unit:'eye'}),
 L('tie','fill','pair','page','M0,.52 C.36,.46 .78,.24 .96,-.18 C1,-.28 1.1,-.28 1.15,-.18 C1.28,.04 1.38,.3 1.36,.52 C1.32,.82 1.26,1.08 1.18,1.32 C1.13,1.46 1.02,1.46 .92,1.36 C.62,1.08 .3,.76 0,.52',{edge:'ink'}),
 // his ears (Ofir 04:47, 04:57): round cups and a slim band; of the earphones and earbuds only what stays outside the ear, no tip
 // the band is half an ellipse over his head: a point's third number under 0 is how much of the way up to the top of his head it goes
 L('headphones','line','one','ink',Array.from({length:33},(_,i)=>{const a=Math.PI*i/32,s=Math.sin(a);return[+(BAND*Math.cos(a)).toFixed(3),+(-.7-s*(TOP-.7)).toFixed(3),+(-s).toFixed(4)]}),{edge:'page',unit:'eye',w:LINE}),
 L('headphones','fill','pair','page',cup(2.74,.36,.36,1.0),{edge:'ink',unit:'eye'}),   // the cushion, on his side
 L('headphones','fill','pair','page',cup(3.16,.34,.46,1.2),{edge:'ink',unit:'eye'}),   // the cup
 L('earphones','curve','pair','ink',[[2.92,.6,0],[2.92,1.7,0],[1.2,1.07,1],[.19,1.64,1],[0,2.14,1]],{edge:'page',unit:'eye',w:LINE}),
 L('earphones','curve','one','ink',[[0,2.14,1],[0,2.58,1],[.44,2.58,1],[.35,3.02,1]],{edge:'page',unit:'eye',w:LINE}),
 L('earphones','fill','pair','page',ear('M2.73,-.48 C2.94,-.48 3.11,-.31 3.11,-.1 L3.11,.55 C3.11,.81 2.73,.81 2.73,.55 L2.73,.28 C2.52,.28 2.35,.11 2.35,-.1 C2.35,-.31 2.52,-.48 2.73,-.48'),{edge:'ink',unit:'eye'}),
 // a round head and a straight stem, as thick at the top as at its round end (Ofir 04:58)
 L('earbuds','fill','pair','page',ear('M2.73,-.48 C2.94,-.48 3.11,-.31 3.11,-.1 L3.11,1.1 C3.11,1.36 2.73,1.36 2.73,1.1 L2.73,.28 C2.52,.28 2.35,.11 2.35,-.1 C2.35,-.31 2.52,-.48 2.73,-.48'),{edge:'ink',unit:'eye'})
];
if(require.main===module)console.log(module.exports.map(l=>'   '+JSON.stringify(l)).join(',\n'));
