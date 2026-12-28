/* circle-framed.js: Jonemo in a frame on another page. Nothing can show outside a frame, so what goes on around it is that page's to do, if it wants to: carry the whole frame.
   Only these messages go to it, and nothing of what is on the screen: { jonemo: 'drop', circle, fall }: the circle is about to come in, and how it falls; { jonemo: 'show', on, after, circle }: his show plays, or not
   any more, and after how many seconds without a touch it begins. circle: x, y, d, its middle and its width with its rim, in the frame.
   From it come 'carry': it brings the circle in itself; 'landed': the circle lies in its place; 'back': his show is over. A page that says nothing gets the circle as big as it is, from its middle (js/circle-place.js).
   CIRCLE_FRAMED(api): circle(), fall(), after(), carry(), landed(), back(). Plain script, no library */
window.CIRCLE_FRAMED = api => {
  'use strict';
  const HEARD = { carry: api.carry, landed: api.landed, back: api.back }, tell = (jonemo, more) => window.parent.postMessage({ jonemo, circle: api.circle(), ...more }, '*'); let told = false;
  addEventListener('message', e => { const what = e.source === window.parent && e.data && e.data.jonemo; if (Object.hasOwn(HEARD, what)) HEARD[what](); });
  return { drop: () => tell('drop', { fall: api.fall() }), show(on) { if (on !== told) { told = on; tell('show', { on, after: api.after() }); } } };
};
