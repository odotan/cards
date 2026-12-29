// A locked card made on Jonemo opens in the web app and the other way round: node card-test.mjs <pin_test> <the package @noble/hashes 1.4.0, unpacked>
import { execFileSync } from 'node:child_process'; import { cpSync, mkdtempSync, writeFileSync } from 'node:fs'; import { tmpdir } from 'node:os'; import { join } from 'node:path'; import { fileURLToPath, pathToFileURL } from 'node:url';
const [test, noble] = process.argv.slice(2), dir = mkdtempSync(join(tmpdir(), 'card-')), at = join(dir, 'card.js');
cpSync(noble, join(dir, 'node_modules/@noble/hashes'), { recursive: true }); cpSync(fileURLToPath(new URL('../../js/card.js', import.meta.url)), at); writeFileSync(join(dir, 'package.json'), '{"type":"module"}');
const { openCard, lockCard, cardKind } = await import(pathToFileURL(at)); let bad = 0; const ok = (v, what) => { if (!v) bad++; console.log(v ? 'right' : 'WRONG', what); };
const W = 'letter advice cage absurd amount doctor acoustic avoid letter advice cage above', env = { ...process.env, ASAN_OPTIONS: 'detect_leaks=0' };
for (const [k, kind, secret, pass] of [[0, 'pin', '4071', ''], [1, 'password', 'correct horse é ü', 'a second wörd']]) {
  const card = execFileSync(test, ['shut', String(k), secret, W, pass], { env }).toString(); ok(cardKind(card) === kind, `${kind}: known for what it is`);
  const o = await openCard(card, secret); ok(o && o.words === W && o.pass === pass, `${kind}: made on Jonemo, opens on the web`); ok(await openCard(card, secret + 'x') === null, `${kind}: a wrong one doesn't`);
  const web = await lockCard(kind, secret, W, pass); const back = execFileSync(test, ['open', secret], { input: web, env }).toString(); ok(back === `0\n${W}\n${pass}\n`, `${kind}: made on the web, opens on Jonemo`);
  ok(execFileSync(test, ['open', secret + '1'], { input: web, env }).toString() === '1\n\n\n', `${kind}: a wrong one doesn't there either`);
}
ok(cardKind(W) === null && await openCard(W, 'x').then(() => false, () => true), 'plain words are no locked card'); process.exit(bad ? 1 : 0);
