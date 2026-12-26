/* What he wears in round, cartoony lines (Ofir 2026-12-26 04:45), like his brows, mouth and hat: no straight edge and no sharp corner.
   Half a shape each, from his neck, in units of shared/styles.js clothes.px, down being more. A path (M start, C curve) becomes the plain points
   the app and the puck already draw. `node suit.js` prints the layers to paste into shared/styles.js. */
const path=(d,n=9)=>{const v=d.match(/[MCL]|-?[\d.]+/g);let i=0,p=[],c;while(i<v.length){const k=v[i++],r=()=>[+v[i++],+v[i++]];if(k==='M'||k==='L'){c=r();p.push(c)}else{const a=r(),b=r(),e=r();for(let q=1;q<=n;q++){const t=q/n,u=1-t;p.push([0,1].map(j=>+(u*u*u*c[j]+3*u*u*t*a[j]+3*u*t*t*b[j]+t*t*t*e[j]).toFixed(2)))}c=e}}return p};
const L=(part,kind,form,tone,d,more={})=>({part,kind,form,tone,...more,pts:typeof d==='string'?path(d):d});
const ear=(d,n)=>path(d,n).map(p=>[...p,0]);   // measured from between his eyes, in radii of an eye
module.exports=[
 L('shirt','fill','whole','light','M0,.6 C.5,.55 .8,.3 1.1,.05 C1.9,.75 2.9,.5 3.8,.95 C4.7,1.4 4.95,2.2 5,4.3 L0,4.45',{edge:'dark'}),
 L('shirt','line','pair','dark','M3.75,2.5 C3.5,3 3.5,3.8 3.6,4.4',{w:.16,without:'jacket'}),
 L('shirt','dots','one','dark',[[0,1.6],[0,2.3],[0,3]],{w:.26,without:'tie'}),
 L('jacket','fill','pair','suit','M1.75,.3 C2.3,.7 3.2,.42 4.05,.88 C5.05,1.4 5.35,2.2 5.45,4.3 L0,4.45 L0,3.75 C1.2,2.9 1.75,1.7 1.75,.3',{edge:'page'}),
 L('tie','fill','whole','tie','M0,1 C.18,1 .22,1.1 .25,1.3 C.32,1.9 .52,2.4 .52,2.85 C.5,3.2 .18,3.5 0,3.55'),
 L('tie','fill','whole','tie','M0,.4 C.3,.38 .58,.42 .53,.7 C.48,1 .34,1.2 0,1.2',{edge:'tie_line'}),
 L('shirt','fill','pair','light','M.04,.5 C.38,.14 .66,-.3 .92,-.42 C1.02,-.45 1.1,-.4 1.15,-.3 C1.28,-.08 1.36,.14 1.36,.34 C1.26,.72 1.14,1.04 1.02,1.24 C.95,1.36 .84,1.36 .76,1.25 C.56,.96 .32,.7 .04,.5',{edge:'dark'}),
 L('jacket','fill','pair','suit','M1.36,-.16 C1.95,0 2.42,.5 2.36,.92 C2.3,1.24 1.98,1.12 1.96,1.32 C2,1.5 2.72,1.3 2.66,1.76 C2.55,2.5 1.3,3.4 0,3.95 L0,3.4 C.85,2.7 1.45,1.4 1.36,-.16',{edge:'page'}),
 L('jacket','line','pair','page','M3.95,2.5 C3.7,3 3.7,3.8 3.8,4.4',{w:.16}),
 L('jacket','dots','one','page',[[.42,4.12]],{w:.32}),
 // his ears (Ofir 04:47): a slim round band and soft cups; of the earphones and earbuds only what stays outside the ear, no tip
 L('headphones','curve','one','ink',[[3,-.75,0],[3.05,.1,2],[2.3,-.7,2],[.95,-1,2],[-.95,-1,2],[-2.3,-.7,2],[-3.05,.1,2],[-3,-.75,0]],{edge:'page',unit:'eye',w:.2}),
 L('headphones','fill','pair','ink',ear('M2.62,-.62 C2.75,-.98 3.16,-.98 3.34,-.6 C3.56,-.14 3.56,.42 3.34,.88 C3.16,1.26 2.75,1.26 2.62,.9 C2.54,.4 2.54,-.12 2.62,-.62'),{edge:'page',unit:'eye'}),
 L('headphones','fill','pair','ink',ear('M2.5,-.56 C2.66,-.54 2.68,.82 2.5,.84 C2.28,.86 2.25,.5 2.25,.14 C2.25,-.22 2.28,-.58 2.5,-.56'),{edge:'page',unit:'eye'}),
 L('earphones','curve','pair','light',[[2.68,.5,0],[2.7,1.5,0],[1.9*.63,1.7*.63,1],[.3*.63,2.6*.63,1],[0,3.4*.63,1]],{edge:'dark',unit:'eye',w:.15}),
 L('earphones','curve','one','light',[[0,3.4,1],[0,4.1,1],[.7,4.1,1],[.55,4.8,1]].map(p=>[p[0]*.63,p[1]*.63,1]),{edge:'dark',unit:'eye',w:.15}),
 L('earphones','fill','pair','light',ear('M2.42,-.3 C2.72,-.46 3.04,-.2 2.98,.12 C2.94,.32 2.82,.4 2.8,.62 C2.78,.78 2.58,.78 2.56,.62 C2.54,.4 2.46,.3 2.42,.2 C2.36,.04 2.36,-.14 2.42,-.3'),{edge:'dark',unit:'eye'}),
 L('earbuds','fill','pair','light',ear('M2.42,-.36 C2.76,-.58 3.12,-.3 3.04,.06 C3,.26 2.9,.36 2.89,.56 C2.88,.76 2.88,.96 2.87,1.12 C2.85,1.32 2.58,1.32 2.57,1.12 C2.56,.8 2.54,.5 2.48,.32 C2.38,.1 2.34,-.12 2.42,-.36'),{edge:'dark',unit:'eye'})
];
if(require.main===module)console.log(module.exports.map(l=>'   '+JSON.stringify(l)).join(',\n'));
