# Install counter

Counts the installs made from jonemo.com/install: which version, and the big or the small Jonemo, by day. Never who installed it. The counts are at count.jonemo.com.

- `worker.js`: the counter and its page. One Cloudflare Worker, one D1 database, no library.
- `wrangler.jsonc`: only for someone who puts it up from a terminal.
- `tests/`: see Checked here.

## Setting it up (once, about six steps, free plan)

On a computer, signed in to Cloudflare:

1. **D1 SQL database** (under Storage and databases) > **Create Database**. Name: `jonemo-count`. **Create**.
2. **Workers & Pages** > **Create application** > **Start with Hello World!** > **Get started**. Name: `jonemo-count`. **Deploy**.
3. Open that Worker > **Edit code**. Delete what is there, paste all of `worker.js`, **Deploy** (or **Save**, then deploy it).
4. The Worker's **Settings** > **Bindings** > **Add binding** > **D1 database**. Variable name: `DB`. Database: `jonemo-count`. **Add binding**.
5. The Worker's **Domains** tab > **Add a custom domain** > **Add domain**. Search for `jonemo.com` alone, press its arrow, type `count` as the subdomain (never leave it empty: that is the app's own address), **Add domain**. Don't press **Onboard domain**. Cloudflare makes the DNS record itself.
6. The Worker's **Settings** > **Observability** > **Logs**: turn the whole switch off, and deploy if it asks.

Open count.jonemo.com: "None yet" means it works. "The database isn't connected yet" means step 4 is missing. The name in step 5 can take a few minutes.

Step 6 is what makes "nothing about you" true. Cloudflare turns logs on for every new Worker, and they can hold the visitor's address and browser for up to 7 days.

As the dashboard was on Dec 28, 2026, when this was set up.

## What the install page does

install/flow.js calls `installed(board, version)` once, after the board's own check of what was written agreed. install/index.html then sends `{ version, board }` once, without cookies or the page's address, and doesn't wait for an answer. It does so only on jonemo.com. The page's security line gets this one address. "What happened" gets a line: Counted, or Not counted and why.

## What it keeps, and what it can't know

- One row for each day, version and board, with a number. The only thing it reads about a request is which page it comes from. Cloudflare itself carries the request, so it sees an address, as with any site on it.
- It counts installs, not devices or people. "Install again" counts again.
- **Made-up reports:** anyone can write a program that claims to be the page, and since nothing about the sender is kept, the counter can't always tell. Against that: only our page's origin (stops other web pages, not programs), only exactly those two values, only one of the five newest versions really out for that board (read from jonemo.com's own versions.json), and at most 300 a day for each version and board. So a flood can spoil a day's number by at most that, and fill nothing up. It is a good guess, not proof.
- Over the free plan's 100,000 requests a day, Cloudflare stops answering until midnight UTC. Installs go on, uncounted.
- Anyone who opens count.jonemo.com sees the counts. Search engines are asked to leave it out.
- **Not counted:** the big Jonemo's own updates over Wi-Fi, and a file flashed by another tool. This is about the install page only.

## Checked here

- `tests/worker.mjs`: worker.js in Cloudflare's own runtime (miniflare 4.20260730.0) with a D1: 31 checks. Counting, 14 kinds of wrong report, other pages, versions that aren't out, forty at once at the limit, jonemo.com down, no database.
- `tests/browser.mjs`: the patched install page in Chromium at https://jonemo.com with a made-up board: big, small, a failed check (nothing sent), the counter off, the counter silent, the `#look-` screens, another address. Then the counts page on a phone and a computer.
- The install page's own test: all 33 cases as before, also with a counter that breaks; told exactly once when an install is good, never otherwise.
- Not checked: Cloudflare itself. It can't be reached from here.
