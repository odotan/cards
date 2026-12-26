/* What he wears, drawn in thin round lines like his brows and mouth (Ofir 2026-12-26 04:45: curvy; 04:56: 'everything should be stroke-like'). Every shape
   is filled with the page's own colour, so that it hides what is behind it, and has a line of the ink round it.
   Half a shape each, from his neck, in units of shared/styles.js clothes.px, down being more. A path (M start, C curve) becomes the plain points
   the app and the puck already draw. `node suit.js` prints the layers to paste into shared/styles.js. */
const path=(d,n=9)=>{const v=d.match(/[MCL]|-?[\d.]+/g);let i=0,p=[],c;while(i<v.length){const k=v[i++],r=()=>[+v[i++],+v[i++]];if(k==='M'||k==='L'){c=r();p.push(c)}else{const a=r(),b=r(),e=r();for(let q=1;q<=n;q++){const t=q/n,u=1-t;p.push([0,1].map(j=>+(u*u*u*c[j]+3*u*u*t*a[j]+3*u*t*t*b[j]+t*t*t*e[j]).toFixed(2)))}c=e}}return p};
const L=(part,kind,form,tone,d,more={})=>({part,kind,form,tone,...more,pts:typeof d==='string'?path(d):d});
// a cup: a tall box with round corners, measured from between his eyes, in radii of an eye
const box=(l,t,r,b,q)=>[[r-q,t+q,-90],[r-q,b-q,0],[l+q,b-q,90],[l+q,t+q,180]].flatMap(([x,y,a])=>[0,1,2,3,4,5].map(i=>{const g=(a+i*18)*Math.PI/180;return[+(x+q*Math.cos(g)).toFixed(3),+(y+q*Math.sin(g)).toFixed(3),0]}));
const LINE=.17;   // every line here, in radii of an eye
module.exports=[
 // just a bow tie (Ofir 05:12): two soft wings, a fold in each, and a round knot over them
 L('tie','fill','pair','page',path('M.12,.62 C.5,.5 .95,.12 1.4,-.02 C1.75,-.12 1.95,.08 1.93,.36 C1.9,.66 1.9,.9 1.95,1.18 C1.98,1.46 1.75,1.62 1.42,1.5 C.95,1.32 .5,.98 .12,.88',12),{edge:'ink'}),
 L('tie','line','pair','ink',path('M.55,.72 C.8,.68 1,.6 1.2,.5',8),{w:LINE,unit:'eye'}),
 L('tie','fill','whole','page',path('M0,.34 C.3,.34 .42,.46 .42,.75 C.42,1.04 .3,1.16 0,1.16',12),{edge:'ink'}),
 // the squarish headphones, solid as in the app (Ofir 05:13: with the round thin band he looked bald): a low band with square shoulders and cups with
 // round corners. Nothing else goes in his ears (05:14)
 L('headphones','curve','one','ink',[[2.95,-.5,0],[2.95,-.1,2],[1.75,-.5,2],[0,-.5,2],[-1.75,-.5,2],[-2.95,-.1,2],[-2.95,-.5,0]],{edge:'page',unit:'eye',w:.27}),
 L('headphones','fill','pair','ink',box(2.43,-.83,3.47,1.07,.42),{edge:'page',unit:'eye'}),
 L('headphones','line','pair','page',[[2.72,-.62,0],[2.72,.86,0]],{unit:'eye',w:.1})
];
if(require.main===module)console.log(module.exports.map(l=>'   '+JSON.stringify(l)).join(',\n'));
