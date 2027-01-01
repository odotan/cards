# Install counter (#30)

Counts how many times Jonemo's software was installed, all versions on the big and the small puck together: by cable from the install page, and over Wi-Fi by Jonemo itself. Never who installed it. The install page at install.jonemo.com shows the count, and for each version of the big puck when it was last installed, in the reader's own time zone; it reads the numbers again once a minute while it shows.

## Its address (since counter version 13)

- **install.jonemo.com** is the install page with the count on it. The Worker passes the page and its files on as jonemo.com has them (the page's own folder, install/, is the root there; images, lang, js, shared, esp32 and css keep their paths) and gives the numbers as `/counts.json`: how many, and of the last 50 the version, big or small, and the minute. The page shows them itself. To have the Worker answer there, the address is added once in Cloudflare: Workers & Pages, jonemo-count, Settings, Domains & Routes, Add, Custom domain.
- The puck reports an update there too (`POST /updated`), and the page an install over the cable (`POST /installed`). Opened at any other address, the Worker sends on to install.jonemo.com; jonemo.com/install leads there as well.


- `worker.js`: the counter and its page. One Cloudflare Worker, one D1 database, no library.
- `port/web.patch`: the install page's side. `port/tools.patch`: its test. Both live since 1.1.485. `port/after-restart.patch`: counts only once Jonemo has restarted.
- `port/device.md`: what the device sends. `port/device.patch`: its code, live since 1.1.490. `port/before-restart.patch`: the same, but sent before the restart.
- `wrangler.jsonc`: only for someone who puts it up from a terminal.
- `.github/workflows/send-counter.yml`, in the repository's own folder for that: sends `worker.js` to Cloudflare, see A newer version.
- `tests/`: see Checked here.

## Setting it up (once, about six steps, free plan)

On a computer, signed in to Cloudflare:

1. **D1 SQL database** (under Storage and databases) > **Create Database**. Name: `jonemo-count`. **Create**.
2. **Workers & Pages** > **Create application** > **Start with Hello World!** > **Get started**. Name: `jonemo-count`. **Deploy**.
3. Open that Worker > **Edit code**. Delete what is there, paste all of `worker.js`, **Deploy** (or **Save**, then deploy it).
4. The Worker's **Settings** > **Bindings** > **Add binding** > **D1 database**. Variable name: `DB`. Database: `jonemo-count`. **Add binding**.
5. The Worker's **Domains** tab > **Add a custom domain** > **Add domain**. Search for `jonemo.com` alone, press its arrow, type `install` as the subdomain (never leave it empty: that is the app's own address), **Add domain**. Don't press **Onboard domain**. Cloudflare makes the DNS record itself.
6. The Worker's **Settings** > **Observability** > **Logs**: turn the whole switch off, and deploy if it asks.

Open install.jonemo.com/counts.json: numbers mean it works; no answer means step 4, the database, is missing. The name in step 5 can take a few minutes.

Step 6 is what makes "nothing about you" true. Cloudflare turns logs on for every new Worker, and they can hold the visitor's address and browser for up to 7 days.

As the dashboard was on Dec 28, 2026, when this was set up.

## A newer version

GitHub sends it: when `worker.js` changes on main, the workflow `send-counter.yml` puts it on Cloudflare in place of the one before, and looks whether the page says the new number. It replaces the code and nothing else, so the database, the address and the switched-off logs stay. Until its two secrets are there it does nothing. To set it up once:

1. In the repository's **Settings** > **Environments**, a new environment `counter`, with **Selected branches and tags** and `main` as the only one.
2. At Cloudflare, an API token with the role Editor for the Worker `jonemo-count` alone.
3. In that environment, two secrets: `CLOUDFLARE_TOKEN`, the token, and `CLOUDFLARE_ACCOUNT`, the account's ID.

Only that one job can read them, only on main, and no pull request or fork. Cloudflare gets no access to the repository. If the token got out, someone could change the counter, but no other Worker; deleting it at Cloudflare ends that.

By hand it is step 3 above alone. The first line of `worker.js` is its version, one more with each change, and the page's last words say which one is live. It makes any table that is missing by itself and leaves the counts so far as they are.

## Putting it into the web app (#4)

Made against the files of 1.1.475. Nothing of yours was changed or pushed.

    cd /mnt/project-files/phrase-to-seed && git apply --check ../install-counter/port/web.patch && git apply ../install-counter/port/web.patch
    cd /mnt/project-files && git apply --check install-counter/port/tools.patch && git apply install-counter/port/tools.patch

- Push it after the setup is done. Before that nothing breaks, but the page would say that it counts, and those installs would be lost.
- RELEASE.sha256 changes for install/flow.js and install/index.html.
- Put `install-counter/` in the repo too, without `port/` and counter-code.txt, so that anyone can read what the counter keeps.

For the change log:

- jonemo.com/install counts each install that worked: only the version, and the big or the small puck. Nothing about who installed it. The page says so. If the counter can't be reached, the install goes on as before.

What the patches do: flow.js calls `installed(board, version)` once, after three things: the board's own check of what was written agreed, it restarted, and its software said "firmware v" and the new version over the cable (the first words of main/main.c, so keep those two words there) without falling over in the next 1.5 seconds. If it doesn't say so within 8 seconds, the install is done but not counted, and "What happened" says why. index.html then sends `{ version, board }` once, without cookies or the page's address, and doesn't wait for an answer. It does so only on jonemo.com. The page's security line gets this one address. "What happened" gets a line: Counted, or Not counted and why.

After 1.1.489, only confirmed installs:

    cd /mnt/project-files && patch -p1 --dry-run < install-counter/port/after-restart.patch && patch -p1 < install-counter/port/after-restart.patch

For the change log:

- jonemo.com/install counts an install only once Jonemo has restarted and says that it runs the new version.

## Putting it into the device (#4)

See `port/device.md`.

## What it keeps, and what it can't know

- The page shows one sum, the last ten installs, and what is on GitHub: `signed` in esp32/release/versions.json, and for the newest version esp32/release/latest-big.json, since a version learns its time in versions.json with the one after it. A version without a signature isn't listed. Behind the sum is a number for each day, version and board, in one table for cable and one for Wi-Fi: the check for made-up reports and the daily limit need the version and the board. A third table, `latest`, holds the newest 50 installs one by one: version, board, way and the minute in UTC, and a running number for their order. Older ones are deleted as new ones come. The only thing it reads about a request is which page it comes from, or that it comes from none. Cloudflare itself carries the request, so it sees an address, as with any site on it.
- It counts installs, not devices or people. "Install again" counts again.
- **Made-up reports:** anyone can write a program that claims to be the page, and since nothing about the sender is kept, the counter can't always tell. Against that: only our page's origin for cable and no page at all for Wi-Fi (stops other web pages, not programs), only exactly those two values, only one of the five newest versions really out for that board (read from jonemo.com's own versions.json), and at most 300 a day for each version, board and way. So a flood can spoil a day's number by at most that, and fill nothing up. It is a good guess, not proof.
- Over the free plan's 100,000 requests a day, Cloudflare stops answering until midnight UTC. Installs go on, uncounted.
- While Jonemo is being made it can also send a crash report, where that was switched on (Settings > General > Advanced). `/crashed` takes only that form: version, page id, cause, places in the code, task, seconds run, KB free; 320 bytes at most, 100 a day, only for a version that is out, and never from a page. The newest 200 stand at `/crashes.json`, for anyone to read.
- Anyone can read the count and the last installs (`/counts.json`): a version, big or small, and a minute, nothing else.
- The list says what was installed, not on which Jonemo. While only one is in use, its newest line for that board is the version on it, apart from the cases below.
- Installs from before counter version 8 are in the count but not in the list: their time was never kept.
- **Not counted:** a file loaded by hand (Update software > From a file) or flashed by another tool, an update on a puck where looking for new versions is set to Never, one whose restart came before the counter answered, and one on a puck that stays off the Wi-Fi afterwards when the counter refused it, as in the first minutes after a release.
- **Counted, though it may not run:** an update over Wi-Fi that is on and checked, but doesn't start. Jonemo then goes back to the version before by itself, and that isn't told. An update is never counted twice from the same Jonemo, unless its settings were cleared in between.

## Checked here

- `tests/worker.mjs`: worker.js in Cloudflare's own runtime (miniflare 4.20260730.0) with a D1: 48 checks. Counting both ways, the list of the last ones and its 50, the change from a counter without that list, on top of the table the first counter left, 14 kinds of wrong report, other pages, versions that aren't out, forty at once at the limit, jonemo.com down, no database.
- `tests/browser.mjs`: the patched install page in Chromium at https://jonemo.com with a made-up board: big, small, a failed check (nothing sent), one that never says it runs (nothing sent), the counter off, the counter silent, the `#look-` screens, another address. Then the counts page on a phone and a computer.
- `tests/device.sh NEWER.C CORE`: the device's own newer.c with port/device.patch, for big and small, with a pretend web, Wi-Fi and memory: what is sent right before the restart and what after it, once for each version, not after a cable install or an update that was called off, and that a counter that is gone, refuses or hangs holds the restart up 3 seconds at most.
- `install-flow.mjs` with tools.patch: all 38 cases, also with a counter that breaks; told exactly once when an install is good and running, never otherwise. It needs a signed latest-big.json: the one in puck-firmware/release has no signature yet, so I signed a copy with a test key.
- Not checked: Cloudflare itself. It can't be reached from here.

## Versions

- 9 (Dec 30, 2026): an install's line is its version and time and nothing more. Below them, every signed version for the big puck that is on GitHub, with the time it was signed.
- 8 (Dec 29, 2026): the last ten installs one by one.
