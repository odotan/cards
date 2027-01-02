// node tools/sign-release.mjs PUCK_FOLDER: signs a new version that waits in release/next-BOARD.json (next-jc3636w518.json is the device's) with the key in the environment (PUCK_SIGN_KEY), as core/release.c reads it,
// and only then makes it the newest one, latest-BOARD.json. So no Jonemo and no page ever sees one that isn't signed.
// The signature goes into the file too, so that a phone can hand it to a Jonemo by itself (main/update.c): its last 1,024 bytes are the notes for what stands before them, in the same form as latest-BOARD.json. Those of latest-BOARD.json are for the whole file.
// Runs on GitHub (.github/workflows/sign-puck.yml). It never prints the key. It signs only a file that is there, whole, and the one its notes say it is.
import { createHash, createPrivateKey, createPublicKey, sign, verify } from 'crypto'; import { existsSync, readFileSync, unlinkSync, writeFileSync } from 'fs';
const NOTES = 1024, at = (process.argv[2] || '.') + '/', stop = (why, code = 1) => { console.log(why); process.exit(code); }, read = f => readFileSync(at + f);
const hex = (read('core/release_key.h').toString().match(/^#define RELEASE_KEY \{([^}]*)\}/m) || [])[1], pub = Buffer.from((hex || '').split(',').map(x => parseInt(x.trim(), 16)).concat(Array(32).fill(0)).slice(0, 32));
if (!pub.some(b => b)) stop('No public key in core/release_key.h yet, so there is nothing to sign with.', 0);
const key = (process.env.PUCK_SIGN_KEY || '').trim().match(/^PRIVATE_only_for_GitHub_([0-9a-f]{64})$/); delete process.env.PUCK_SIGN_KEY;
if (!key) stop('The secret PUCK_SIGN_KEY is missing, or it is not the private key from the page (it starts with PRIVATE_only_for_GitHub_).');
const secret = createPrivateKey({ key: Buffer.concat([Buffer.from('302e020100300506032b657004220420', 'hex'), Buffer.from(key[1], 'hex')]), format: 'der', type: 'pkcs8' }), open = createPublicKey(secret);
if (!open.export({ type: 'spki', format: 'der' }).subarray(-32).equals(pub)) stop('The secret PUCK_SIGN_KEY does not belong to the public key in core/release_key.h.');
for (const board of ['jc3636w518', 'big', 'small', 'viewe', 'waveshare']) {   // big: what the device was called up to 1.1.678, which goes out under both names, so that one with an older version finds it; the last two: other boards, which only the install page asks about
  const note = 'release/next-' + board + '.json', newest = 'release/latest-' + board + '.json'; if (!existsSync(at + note)) continue; const r = JSON.parse(read(note)), wrong = w => stop(note + ': ' + w);
  if (r.board !== board || !/^\d+\.\d+\.\d+$/.test(r.version) || !['jonemo-' + board + '-' + r.version + '.bin', 'jonemo-' + board + '-v' + r.version + '.bin'].includes(r.file) || !/^[0-9a-f]{64}$/.test(r.sha256)) wrong('not as it should be.');
  const sum = b => createHash('sha256').update(b).digest('hex'), bin = read('release/' + r.file), sha = sum(bin), beside = read('release/' + r.file + '.sha256').toString().split(/\s/)[0]; if (sha !== r.sha256 || sha !== beside) wrong(r.file + ' is not the one its notes say it is.');
  const when = new Date().toISOString().slice(0, 19) + 'Z', notes = sha => {
    const text = Buffer.from('Jonemo software\n' + board + '\n' + r.version + '\n' + sha + '\n'), sig = sign(null, text, secret); if (!verify(null, text, open, sig)) wrong('the signature does not check.');
    const dated = sign(null, Buffer.concat([text, Buffer.from('signed ' + when + '\n')]), secret);   // the time stands in a text of its own: the first one has to stay what the versions out there check
    return JSON.stringify({ board, version: r.version, file: r.file, sha256: sha, sig: sig.toString('hex'), signed: when, signed_sig: dated.toString('hex') }) + '\n';
  };
  const own = notes(sha); if (own.length > NOTES) wrong('its notes are too long.'); const whole = Buffer.concat([bin, Buffer.from(own.padEnd(NOTES))]), all = sum(whole), list = read('release/versions.json').toString();
  writeFileSync(at + 'release/' + r.file, whole); writeFileSync(at + 'release/' + r.file + '.sha256', all + '  ' + r.file + '\n'); writeFileSync(at + 'release/versions.json', list.replace(/\{[^{}]*\}/g, e => JSON.parse(e).file === r.file ? e.replace(sha, all) : e)); writeFileSync(at + newest, notes(all)); unlinkSync(at + note); console.log('Signed ' + r.version + ', ' + board + '.');
}
