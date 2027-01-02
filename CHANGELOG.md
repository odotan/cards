# Change log

One entry per version. The version is written in one place only: PAGE_VERSION in index.html. Every save gets the next number and its own entry here.

Version 1.2, thanx, stands beside version 1.1 at /thanx/ until it takes its place. Its number is written in one place as well: THANX_VERSION in thanx/index.html. The two lines share one count after the second dot.

## v1.2.680 (2027-01-02)

The first version of thanx, version 1.2: a new interface, so far for the web app, at its own address, /thanx/ (and /1.2/). Version 1.1 stays as it is on the first page and on the device.

- **Four interaction areas in place of the falling circles.** Circles come in from the left, right, top and bottom of the round screen; only the ones that can be used show. Each is tapped, or swiped inwards, and some are held. Outside circles of 360 on a screen of 360, 280 from the middle, and every page can give its own numbers
- **The X of the thanx logo** in the middle of the first page, 100 wide and upright. It is a reminder of the four areas and isn't on every page
- **One light over the whole screen, like a dome**: a shine and a shading at the edge, from the upper left. The areas, the X and the words under it are flat. Over a code the shine is weaker, for the camera that reads it
- **Codes stand in the exact middle, turned as a diamond**, as large as the circle allows, with their words along the rim. A page with a code has no area: a tap or a swipe anywhere goes on, a swipe up from the bottom goes back
- **The online and offline flow, on two phones, with Bitcoin.** One phone is offline and keeps the seed phrase: it creates twelve words or takes typed ones, shows its address as a code, checks a payment, is held to sign it and shows the signed payment. The other is online: it reads that code, looks up the coins, takes who gets how much, shows the payment as a code, reads the signed one and sends it. Nothing is kept on either phone, and Close takes the words out of the page
- Highlighter pink and green on dark violet. The areas at the sides are pink, those at the top and bottom green; each has its words, so the color is never the only thing that tells two apart
- Every number of the look is in one sheet, thanx/look.js, and each part is one file: areas, X, dome, code, the round screen. The wallet, the camera and the libraries are the ones of version 1.1
- The device has nothing of it yet

## v1.1.679 (2027-01-02)

- **The device's files are named after its model, JC3636W518**, no longer "big". This version is out under both names, so a device with an older one finds it; from the next version on there is only the new name. Its updates, the install page and the install count know both
- **The update's steps wait for the screen.** The time that a step can be read begins once the screen has drawn it, and only then the next one comes, up to the restart. A screen that hangs is waited for three seconds
- The update says "Switching to v1.1.679 in", "Switching" and "Switched" in place of "Swapping". Three dots run from one to three, and from one again, beside every step that is under way, also while a per cent shows
- "Where will you keep a copy?": the fourth place reads "Saved on the removable storage SD card in this device", and the rows fade at the page's edges while it scrolls
- The web app has nothing new but its number

## v1.1.678 (2027-01-02)

- **The gliding second hand on the screensaver runs evenly.** It was drawn into the clock's own pictures, which come at their own pace, and so it went by fits and starts. Now it is drawn in every picture of the screen. So far only with Jonemo in front of the clock. Settings > General > About shows how many pictures a second it gets, and the longest wait between two
- **"Where will you keep a copy?" has plainer words**: on paper, which is required, temporarily on the device until it powers off or restarts, saved on its internal storage, or saved on the removable SD card in it. The lock of a place stands under it and says what it does. The page scrolls
- **The first page after a reset: the circles 1 to 4 bounce about** like the two that are held for a reset, slowly enough to tap them in their order. A finger on one holds it
- The web app has nothing new but its number

## v1.1.677 (2027-01-02)

- **The clock on the screensaver shows between his eyes.** Everything inside an outline round him hid the clock behind him, also where nothing of him was. Now each part hides only what is right behind it, whatever he wears
- **The clock on every page keeps its place when its size changes.** It came in from over the edge of the glass at each change, and could stay there when the next one came soon after
- **A Wi-Fi that let the device in once is joined again without its password.** The last ten are kept. Only if the password is refused it is asked for again, and a new one that works takes its place. Where the last one isn't in reach, the device joins another one that it knows. Forget takes away the one it is on, Reset all of them
- **Settings > General > Restart.** At once; only with a seed phrase that is kept nowhere it asks first. The page "Wi-Fi did not start" has it too
- **A new version comes from the nearer of two places first**, and the other one after that. A download that has to begin anew says "Trying again"
- The update's last steps are always drawn: Swapping, its check mark, Restarting. With little memory the screen stood still meanwhile
- What the device waits for has three dots until it is done: each check of the signature, Swapping, and a download before its first per cent. The countdown says "Swapping in"
- Software Update says "You have v1.1.677", and under it until when that was the latest version
- The web app has nothing new but its number

## v1.1.676 (2027-01-02)

- **The Wi-Fi of the device starts again every time.** "Your Wi-Fi did not answer" and "GitHub did not answer" came up on a Wi-Fi that was fine: the chip's own memory, which only the radio can use, had become too little. Sending and the number dials, new in 1.1.664 to 1.1.666, had taken 14 KB of it. 53 KB of fixed tables now lie in the outside memory, and 64 KB, twice as much as before, are kept free of the many small things that a page is made of
- Does the radio not start at once, it is tried twice more before the page says so
- **Software Update says what really went wrong**: the Wi-Fi itself didn't start, with how much memory there was; the network took the device in but gave it no address; or GitHub didn't answer. Under it stands a short code with the number of the cause
- Sending says the same when the Wi-Fi doesn't start
- The web app has nothing new but its number

## v1.1.675 (2027-01-02)

- Install page: what it says before an older version goes on stands on lines of its own, and no longer runs under the two circles
- The device is unchanged, it stays at 1.1.672

## v1.1.674 (2027-01-02)

- **Install page: any version can be installed, not only the newest.** Download it from the list, press "From a file", pick it, and it goes onto the device the same way as the newest. Install stays the large circle and still takes the newest
- Only a file that the list of versions knows by its SHA-256 is installed. One that is changed, not whole, or for another board is left alone, and the page says so
- Before an older version goes on, the page says what it does with what is on the device. The wallet stays where it is. Up to 1.1.536 there is no PIN, so a wallet behind one is hidden until a newer version is on, and up to 1.1.508 only the first wallet shows. With automatic updates on, the newest version soon comes back
- Versions up to 0.0.18 are refused, because they would clear the settings and a kept wallet. All later ones can be installed
- "Check connected device" goes off with such an install, or the page would put the newest on again at once
- The newest versions for VIEWE and Waveshare are read from device-files now, where new ones come out
- The device is unchanged, it stays at 1.1.672

## v1.1.673 (2027-01-02)

- **Only the newest device file is kept beside the code.** The 19 before it, 1.1.648 to 1.1.667, went from this site and from the branch device-files. They open from the history, like every older one
- In the list on the install page each link leads to that version's own place for good: from 1.1.672 on its release, before that the history. None leads to the newest file as it lies for installing, so no link changes or breaks when the next version comes out
- The button that installs goes on taking the newest file from device-files, because a browser doesn't let a page read a release
- 1.1.672 stays on main for good, as the step for devices up to 1.1.667. The newest files of the other boards stay too
- The device is unchanged, it stays at 1.1.672

## v1.1.672 (2027-01-02)

- **A device fetches a new version from its release on GitHub**, where each one stays for good. A device that heard of a version just before the next one came out still gets it, so older files no longer have to be kept anywhere for that. Is a release not to be had, it takes the file from the branch device-files, where it looks for the newest version
- GitHub leads from a release to another address, where the file lies. The device follows that only for this download and only over https. Nothing else changes: our signature and the SHA-256 are checked before anything is written, and the written copy once more
- This is the last version whose file goes into main. It stays there with its signature for good: a device up to 1.1.667 looks only there, and after this one it finds all later ones, however long it was off
- Web app: unchanged, but for the number

## v1.1.671 (2027-01-02)

- Install page: what it puts on a device comes from the branch device-files, the same place where a device looks over Wi-Fi, and no longer from this site. As before, the page takes only what has our signature and the right SHA-256
- In the list of versions, one from the next version on leads to its release on GitHub, an older one to the history, and the last 20 to this site
- The device is unchanged, it stays at 1.1.667

## v1.1.670 (2027-01-02)

- **The older device files are off the site.** 320 of 344 went, 857 MB. The last 20 versions stay, and the newest file of each other board. Every older version in the list on the install page opens from the history, where nothing was touched
- **New versions no longer pile up**, from the next one on. Each is kept once, as a release of this repository with its signature beside it. The newest files stand on a branch of their own, device-files, which is always one commit without a past: the newest notes, the last 20 versions and the speech files. Main gets only the list and the signature
- The device will look in that branch. Up to 1.1.667 it looks on main, so the next version comes both ways, and a device that is behind takes that one first and then finds the newer ones
- esp32/tools/keep_last.py takes out what falls behind the last 20, at each signing (.github/workflows/sign-puck.yml), and only what the history has byte for byte
- The device's software is unchanged, it stays at 1.1.667

## v1.1.669 (2027-01-02)

- Install page: it loaded itself again and again. It still carried the number 1.1.638, so each time it looked it took the newest version for a newer page than itself. It has the real number again, and the script that raises the number sets it on both pages, whatever stood there before
- Any page of ours that was loaded again for a newer version and still isn't it, as when a server hands out an older copy, now waits a minute before it tries once more
- The device is unchanged, it stays at 1.1.667

## v1.1.668 (2027-01-02)

- Install page: in the list of versions, only the last 20 are files on this site. An older one opens from the history on GitHub, out of a commit that still has it. Its SHA-256 in the list is the same as before
- esp32/release/versions.json names that commit beside each older file ("commit"). The older files themselves leave the site in the next step
- The device is unchanged, it stays at 1.1.667

## v1.1.667 (2027-01-02)

- **The keys stay on a phone without internet, and the device sends.** The device hears that phone's watch key: I have a seed phrase > Receive watch key. From then on it shows those coins and their amounts, and it can't spend them: no key ever comes to it
- **Sending from there**, Bitcoin only so far: the arrow on the address, the address by sound, the amount, the fee and the check, as with the keys on the device. Then the device shows the payment as a code, the phone scans it and signs, and plays the signed one back. The device takes it only when it is the very payment it made, shows it once more, and sends it after a hold
- The phone's side: Watch key has a sign that plays it to a device, and so has a signed transaction. Both go only to a device whose lock was scanned first, so nobody near can read them
- The watch key holds the accounts of Bitcoin, Ethereum and its networks, Dogecoin, Litecoin and Dash, and one address each of Solana, XRP and Tron. The device shows only these coins then
- Home of such a device has My coins, and Forget watch key. A seed phrase that comes in later takes its place; Reset takes it away too
- On the pages that play something the circles have the base colors, and the one to tap is at the right
- Web app: after a transaction was signed its page could come back without its circles, since they were still on their way down when the code opened. They come down now

## v1.1.666 (2027-01-02)

- **A device that is online sends Bitcoin by itself.** The arrow on a Bitcoin address asks who sends it: This device, or Another device, which is the way there was. With This device the whole way is: the address of whoever gets it by sound, the amount on number dials, Slow, Normal or Fast with each one's fee, the check, a hold, the PIN, signing with the Wi-Fi off, sending, and a second server asked whether it knows the payment
- **The address comes by sound from a phone, and nothing is typed.** The code on the device opens this page on any phone: there the phone scans or pastes an address and plays it, locked with the device's own key. The page works without internet too, once it has been open on that phone. It takes Bitcoin addresses only, and an amount in the code comes along
- **The whole address is on the device before the hold.** It says what the phone played, so it has to be compared with the address one was given, not with the phone
- The coins are looked up at the servers the amounts come from. Each coin that would be used is checked against its own earlier payment, so a server can't lie about its amount and with it about the fee
- "Sent" shows only once a server other than the one that took it knows the payment. Until then the page says it isn't sure, and sends the very same payment again on a tap: it can be paid once only
- What is left goes back to the address that pays. Up to 24 coins go into one payment
- The number dials are on the device now, as on the web app's Send page
- Other coins, and a device that only holds a watch key, send as before through another device

## v1.1.665 (2027-01-02)

- **Software update shows every step**, in the order they run: Downloading, Checking downloaded signature, Writing, Checking written signature, the countdown, Swapping, Swapped, Restarting. Each good result shows only once its step has come out well. The steps are the same over Wi-Fi, for an update that starts by itself and, without the countdown, for a file from a phone
- What was written is checked against the signature now: it is read back out of the flash and its SHA-256 compared with the signed one. Before this only the built-in sum of the program was checked there
- The swap is the one short note in the flash that says which of the two places starts next. It is made only after both checks, so a device never starts a half written version: until the swap it starts the old one
- Where the copy isn't good, or the swap fails, the page says which of the two it was and that the old version stays
- With too little free memory for the whole file, downloading and writing take turns and the signature is checked after that. The page says "Downloading and writing" then, and the signature's steps follow
- After an update the check mark could stay on the page under the circles where the new version waits for an answer. It goes now
- The update to this version is still shown by the version before it: the new steps are first seen with the one after it

## v1.1.664 (2027-01-02)

- Reset is under Settings > Security now, no longer under General, on the web app and on the device. In the web app Security is there without an open wallet too, since Reset has to be
- First setup, Where will you keep a copy?: a line says that the seed phrase is on the device temporarily, which was so all along, and the two places where it lasts say so, Stays on this device and Stays on an SD card
- First setup, Should this device go online?: Yes said that the device sends payments itself and needs no other one. It doesn't: to pay, a phone with a camera is needed, online too, and the page says so now
- Reset with the device's memory and the SD card both chosen names them: "Erase device memory and SD card?", and the line under it says that the seed phrase is deleted from both
- **Spare servers**, in the web app and on the device. Until now each coin had a single server for its amount, and where that one gave no answer nothing was shown. Now there are up to five for each coin, run by others: five for Bitcoin, Ethereum, XRP, TRX, Base, Arbitrum, Optimism, BNB Chain, Avalanche and Linea, four for Solana, Polygon and zkSync, two for Litecoin, Dogecoin and Dash, where no more were found that need no account or key. USDC and USDT use those of their network. They are asked one after the other, never together, since each one that is asked learns the address. Each has 5 seconds, and the one that answered goes first from then on, as long as the page is open or the device is on. All of them are listed in shared/amounts.js
- In the web app they also help with the coins that can be spent, the fees, earlier payments and sending. A server's answer counts only where it makes sense, otherwise the next one is asked.
- Sending hands the same signed payment to the next server where one gives no answer, so it can't go out twice, and "already known" counts as sent. Where no server says whether it went out the page says that, in place of saying that it wasn't sent, and that it's safe to send it again
- An amount that couldn't be read is never left empty or shown as 0: a coin's page says "Couldn't read the amount", and "Looking up the amount" while it is asked for. The wheel with a dollar coin's networks and the Send page say "amount not read". A device that is kept offline looks nothing up and says nothing of it
- Send, in the web app: Scan address is the large circle until a whole address is in, then Check it is. The small scan sign beside the address is clear of the text
- **Number dials**: the amount on Send, in the web app, is set as on a combination lock, a dial for each digit, in place of typing. A tap on the amount opens them. Up and down turns a digit, sideways brings the others, with as many after the dot as the coin has, eight for Bitcoin. Left of the dot stands one faint 0 more: turned or tapped it is a digit, and the next faint one comes, up to the largest amount there can be. At the start and after Zero the dot is in the middle. Under the finger a digit stays on its number and then jumps to the next, one for each half of a number's height. Sideways they stop between two digits, and near the dot they go back to it. A tap moves no number. Under the dials stands the whole amount, the digit in front underlined
- The dials are a part of their own, js/number-dials.js, for every place where a long number is set. They stand on the one shared carousel, which has two new kinds: a low drum for one digit, and a strip that carries wheels side by side
- **Spin a seed phrase**, in the web app and on the device: the numbers reach the edge of the screen and stand upright at the right, where a small window shows the one that counts. The same number stands large in the middle and runs as the wheel does, so both always agree, and fast ones blur instead of jumping. The pointer is inside the ring, points outward to the window, and the pegs still flick it. How the wheel turns, where it stops and what goes into the seed phrase are as before
- The guide says spare phone, and device

## v1.1.663 (2027-01-02)

- New in the web app, Settings > General > Developer > Face to face: two phones are held screen to screen, one of them upside down, so that each front camera looks at the middle of the other screen, and pass a sample picture by QR codes. One taps Send, the other Receive. Each piece that is across ticks, three ticks in a row say that all is, and the page after it says how long it took and how well the camera read
- Both show a code all the time: the sender the pieces, the receiver which ones it has. The sender goes on without waiting and shows once more only what is missing. It starts with codes of large squares, puts more into each one as long as they are read, and less again once they are not
- The front camera can't focus that near, so its picture is made small and read whole, many times a second, in two ways that take turns: one for shade, one for too much light
- It is a trial of its own: no words, keys, addresses or payments go through it. The device has no camera and is unchanged, it stays at 1.1.662

## v1.1.662 (2027-01-01)

- Settings > Display > On every page has two check marks now, Eyes and Clock, and both can be on. Eyes: Jonemo's or those of My avatar. Clock: Digital or Analog, a ring with two hands, and its Size, Small, Medium or Large. With both on the time stands right under the eyes, as one piece, in the place the eyes have on each page; on a page with a name that room is small, so both are smaller there. With only the clock on it stands where the eyes would, as before. The page itself has three rows as Screensaver has, and shows each choice at its own top at once
- What was chosen there before stays: Jonemo or My avatar are Eyes on, Clock is Clock on with Digital, Off is both off
- On the first page the line What is Jonemo? moves down under the time when that stands under the eyes
- The small 8 of that time had lost its last stroke on the device, since its line has more points than were kept for a digit. It is whole now

## v1.1.661 (2027-01-01)

- The PIN pad on the device shows the digit typed last in its place for a second, then it is a dot like the others, and the next digit typed makes it a dot at once. The numbers lie somewhere else each time, so this is how a finger knows that it hit the right one. Whoever looks on can read that one digit for that second
- After the first wrong PIN there is no wait any more: the page says how many tries are left and the numbers fall anew. From the second wrong one on the waits are the ones there were, in the same order: 30 seconds, 30 seconds, 5 minutes, 10 minutes, 1 hour, 4 hours, 1 day and 5 days. The wait of 10 days, which came last, is gone with that, and the tenth wrong PIN erases as before
- The screensaver's bulb on the device has three steps, a tap for the next, each until the screensaver is left. Off, with no rays: the light dims and the device locks as Brightness and Require PIN say. Low, with three rays: the light dims and stays dimmed, and nothing turns off or locks. High, with five rays: the light stays up and nothing locks. A lit bulb stays in view. The line in the middle says which step it is for three seconds, and for off what will happen and when, as in Dims in 10 sec, locks in 40 sec. Once the bulb is off again, the time until the lock begins anew

## v1.1.660 (2027-01-01)

- Settings > General > About has the line What is Jonemo? above Why is Jonemo safe?, in the web app and on the device. It plays the guide at any time, with a seed on the device or a wallet open too. A tap, or its end, leads back to About
- The screensaver's lit bulb on the device has all five rays from the start. While the lock stood at the bottom too, the list that holds the drawing of both was full, and the last two rays were left out until the lock had gone

## v1.1.659 (2027-01-01)

- Settings > Display > Screensaver reads as rows, in the web app and on the device: every name ends at the glass's middle line, its check mark stands on that line, and what belongs to it begins on the other side. Name and value stand close together, one row clearly apart from the next. From right to left the same, mirrored
- Seconds has its own check mark there, the same setting as No seconds on the clock's page, and beside it a choice of two, Jump or Glide. Both are pale while there is no clock
- A small arrow after the avatar's and the clock's name: a tap on the name opens its page. The arrow keeps beside the word while the wheel turns
- The page Avatar works like the clocks' page: whoever is chosen stands there larger and alive, with the name and a dot for each below. A swipe sideways brings the next, and the one that shows is the one chosen. My avatar is left out while none is made. A swipe up leads back to where the page was opened
- Cap, headphones and tie in front of the clock in the web app: each is solid by itself, as on the device, so that the corners between them show the clock
- Web app: About has its names up to the middle and the values from there, as on the device
- Web app: the first page has a link beside the globe, Set up my device, to install.jonemo.com, the page that puts Jonemo on a device. It opens beside this one and goes away once there is a wallet
- Web app: an open page loads a new version by itself again. It looks once a minute, and one look that never got an answer, as on a phone that went to sleep in the middle of it, used to stop all later ones. Now the next look goes on without it, and the page also looks when it comes back in any of the ways a phone has. It still waits while there are words in it, and now also while something is being done on a page, and says at the bottom right that one is ready
- The first page: What is Jonemo? stands below the eyes, and is gone while he says something, so that it is never in the way of his tips. Web app and device
- The clocks' second hand stands where the time says, however long a picture takes. It used to add up the time between pictures, lost some of it with each slow one, and jumped to the right place at every full second: that was the skipping of Glide
- The screensaver on the device: the bulb is larger and higher, in the place of a clock's 12, which gives way to it. The lock is larger and stands just above the home bar, which now comes and goes with it, at its usual place. Jonemo keeps clear of both

## v1.1.658 (2027-01-01)

- The screensaver's clock, with Seconds on Glide, goes evenly behind Jonemo on the device: the picture of it was made five times a second, now it is made as often as its hand needs it, and no more often than that
- Jonemo in front of the clock with a cap on and hair or headphones under it: no box of empty page around his head any more. What the cap hides of the hair and the headphones now gives back whatever stands behind him. Every part he can wear was looked at, and only the cap did it
- The corners between his cap, his headphones and his tie no longer cover the clock either
- The lock's PIN page: a swipe up goes back to the screensaver, or to the dark page where there is none. The device stays locked, what was typed is forgotten, and it isn't a wrong try

## v1.1.657 (2027-01-01)

A guide that Jonemo acts out, the signature's check on the update page, check marks that pop in, and a fixed rule for where his eyes stand
- "What is Jonemo?" stands on the first page, in the web app and on the device. It opens a guide of 13 moving scenes: what the keys are, why an offline device holds them, how words, watch key and payments go between the two, and what the app can do on one device. It also starts by itself after ten seconds without a touch, once per start, and never once there is a seed. A swipe sideways turns the scenes, a tap ends it. "client-side only" in it opens a page that explains the term.
- The scenes, their texts and their times stand in one file, shared/tour.js. The web app plays it (js/circle-tour.js), and the device plays the same one (esp32/main/tour.c, made from it by esp32/tools/tour_data.mjs).
- Software update, over Wi-Fi or from a phone: between Downloading and Writing the page now shows "Checking signature" with a check mark that isn't lit, then "Signature valid" as it lights. It is the real check, of the release's signature and of the whole file against the signed sum, in memory and before the first byte is written. If it fails, nothing is written and the page says so. With too little memory the file is still written piece by piece and checked before the device switches to it. The step shows from the next update on.
- A check mark that is turned on fills from left to right as before, then swells past its size and settles, half a second in all. The same everywhere, from one pair of numbers in shared/styles.js.
- The eyes have three places: top middle, right middle, and the very middle. A page names its own, and they leave it only when something drawn there is in the way, at its widest text; then the next free place, and last a smaller size. On the update page they stand right of the percent and no longer touch it.
- On the page Rotation the eyes stand near the angle, clear of the whole way round that the mark is turned on.
- A text in the web app, when a device with the seed is online: "This device is online. For the most safety, turn on airplane mode."

## v1.1.656 (2027-01-01)

The web app signs a payment that another device made, and opens without internet
- Two phones can now do what a phone and the device do: one online with only the watch key, one in airplane mode with the seed phrase, both with this same page. New in Your wallet: Sign a transaction. The online phone makes the payment; the other one scans its code, or hears it.
- It shows how much, the whole address it goes to, and the network fee, all read from the payment itself, and warns of a fee that is out of proportion. Hold the circle for five seconds to sign. The signed transaction then stands there as a code; the online phone scans it, checks it against the payment that it made, shows it, and sends it.
- Sound goes only encrypted. The offline phone shows its lock code, the online one scans it, then plays. Without the lock a payment isn't played any more: "Play without it" is gone. As QR codes it still goes without one.
- Solana works too, in two steps: the payment first, then a go signal that is good for half a minute, as a code or as sound.
- A payment of another wallet is refused before it can be signed. For coins with one sender, such as Ethereum, the online phone now also checks that the signature is from the address that pays.
- The page keeps a whole copy of itself, some 5 MB, and opens without internet once it was opened there. Every file of the copy is checked against RELEASE.sha256 first. With internet the page always comes from the network, so an online phone stays on the newest version. New files: sw.js and js/keep.js.
- Two texts promised too much. The web app's "For the most safety" now says airplane mode, and how the two phones work together. The device's page says that it shows amounts by itself, while a payment is still made and sent on a phone or computer.
- Scanned or heard texts that don't fit are now called "not from Jonemo", no longer "not from Cards".

## v1.1.655 (2027-01-01)

Hebrew and Arabic: the waiting dots come after the last word
- A line that waits, such as "Looking for Wi-Fi", "Checking your PIN", "Waiting for an SD card" or "Joining" a network, shows three dots that come one by one. In Hebrew and Arabic they lay over a Latin word at the end of the line. They now stand on its left, where the line ends, and come one by one from there.
- The cause: their place was taken from the last letter of the text, and in a line from right to left the last letter of "Wi-Fi" is not where the line ends. It is taken from the row itself now, in every language, for a line of two rows too.

## v1.1.654 (2027-01-01)

Hebrew and Arabic on the device, from right to left
- The device speaks eight languages now: Hebrew and Arabic came last, in Settings > General > Language and on the first setup's language page.
- Both run from right to left on every page: titles, circles, lists and their dots, the tables on About and after an update, the long texts that turn, his spoken lines and the page Create another avatar. A Latin word, a number, a version, a date and a time of day in such a line keep their own order. Switches, wheels and circles stay where they are in every language.
- Arabic letters join: each text is joined when it is packed, so the device does nothing more for it. Letters: Heebo for Hebrew and Noto Kufi Arabic for Arabic, both under the SIL Open Font License, drawn in the sizes of the others and unpacked only when they are needed.
- A name in the list of languages can be read by whoever speaks it, each with its own letters.
- Words in a circle: every one leaves the same room to the edge. Where a longer word of another language did not, as on the language page and in the two circles to hold, its letters are a size smaller. German says "Wählen" under the languages.
- Hebrew takes about 23 KB with its letters, Arabic 59 KB. 320 KB are free beside the speech files.
- For whoever works on it: esp32/tools/arabic.mjs joins, esp32/tools/letters_more.py names both fonts and their hashes, esp32/main/one_line.c has what LVGL lacks for lines from right to left.

## v1.1.653 (2027-01-01)

German, French, Portuguese and Russian on the device
- The device speaks six languages now. German, French, Portuguese and Russian joined English and Spanish: on the first setup's language page and in Settings > General > Language, each under its own name.
- Where the web app says the same words, the device takes them from the same files; what only the device says is in lang/device. A text with no translation yet shows in English. Seed words stay English, and what the user typed is left alone.
- Letters: ä, ß, ç, ã and the others were there since Spanish. Russian brought its own, from the same Montserrat as the rest, and they are unpacked only when Russian is chosen. Where a wheel's large letters lack one, the word is drawn one size smaller.
- Each language takes about 17 KB, Russian with its letters 47 KB.
- For whoever works on it: esp32/tools/lang_data.mjs packs them, esp32/core/letters_cyrillic.h names the font and its hash.

## v1.1.652 (2027-01-01)

USDT on Base and Linea, marked as bridged
- USDT is there on two more networks: Base and Linea. Its issuer makes none there. What is on them is a copy that the network's own bridge gives out for USDT it holds on Ethereum, so it is called what it is wherever the network is named: "Base (bridged)", "Linea (bridged)". They stand at the end of the wheel, behind the networks that the issuer names itself.
- The word stands in the wheel, on the coin's page and its back, on Send, where a payment is checked, and on the device's page before signing.
- Only copies whose address the bridge's own makers name went in. Base: the list of the Superchain's makers, and the contract itself was made with the bridge's address and that of Ethereum's USDT. Linea: the network's own list. Both count in 6 digits, as on Ethereum. Copies on BNB Chain and zkSync are not in, since no such page was found for them.
- For whoever works on it: shared/amounts.js, SHARED_TOKENS, copies.

## v1.1.651 (2027-01-01)

USDC and USDT: choose the network, then swipe through its addresses
- On the page of USDC or USDT a tap on the network's name, as in "USDC on Ethereum", opens a wheel with every network the coin is on and, beside each, what is on it. Choose goes back to the coin's page on that network. The names stand in the middle until an amount is known.
- Up and down on that page are the addresses of the network chosen, 1, 2, 3 and on, and no longer one network after the other. Solana and Tron have more than one address there now too, as far as the wallet can tell them: a watch key has Solana's first one.
- The network chosen for each of the two coins stays, also after a restart.
- Web app, Send: a tap on the network in the second row opens the same wheel, and what was typed stays.
- The name of the coin with its amount gets a little smaller before the amount moves to a row of its own.

## v1.1.650 (2027-01-01)

The Send page has room for everything, and a hidden key is three soft rows
- Web app, Send: the box for the address was 110 dots high, as the page's older style sheet gives every text box at least that, and it lay unseen over "All of it", Normal and Fast, so a tap on those landed in it. It is now as high as the rows in it: one while it is empty, two or three with an address. No box gets a frame when it is tapped.
- Web app, Send: the page is laid out anew from the top. The address, the amount, the tag and the fee each have a place of their own, and the title no longer pushes one onto the next. The network stands in the second row: "From #1 on Ethereum".
- The back of a coin's page shows a hidden key as three straight rows of one length. Each fades and blurs only at its own two ends, and softly over the first and under the last; the box round them is gone. What is blurred are made-up marks, as before, never the key. The soft edge is dotted on the device, so that it has no rings.
- Web app, screensaver: the avatar, with arms, legs and all he has on, stands in front of the shade at the edge of the glass, as on the device.

## v1.1.649 (2027-01-01)

Lists switch what is under the finger, and end where they end
- Web app, Parts: a tap on a check mark switched another part, or one that isn't shown. The list leaves out the parts that the chosen avatar doesn't have, but a tapped row was looked up among all of them, so after each one left out it was one further off. It is now looked up in the list that is shown.
- Every wheel, on the web app and the device, finds a tapped row in one shared way: the one drawn nearest to the finger, also while the wheel still moves. A tap beside the rows does nothing. Where two wheels are close together, the nearer one turns.
- Lists of names stop at the first and the last with a soft give and no longer go round: languages, coins, and the words of a story. Only numbers that roll over go round: hours, minutes, days, months, and an angle.
- Web app: Copy beside the words or a story asks first: "Copy your words?" "Other apps can read them." One circle, held for 2 seconds with the ring filling round the finger, and the words are copied as the finger lifts. A swipe up goes back, and nothing is copied. Skipping the check of a written copy takes two holds of 2 seconds, as on the device, no longer 5.
- From a file takes only what we signed, as over the Wi-Fi: the signature, the version and the sum of the file are checked before anything is written. The signature lies in the file itself, its last 1,024 bytes, and is added when a version is signed. Files of older versions don't have it and are refused.
- Update without PIN moved to Settings > General > Advanced, for as long as there are switches for testing. It holds for From a file too. Without those pages it counts as off.
- A text that has no translation on the device yet shows in English, and the language stays. What is missing is listed in lang/device/missing.txt.

## v1.1.648 (2027-01-01)

Software update has a switch to let updates in without the PIN
- Settings > General > Software update > Update without PIN, there only while a PIN is set, and off at first. On, a new version goes in as if there were no PIN, and with Auto update by itself again while nobody is there. Turning it on asks for the PIN, turning it off doesn't.
- Setting a first PIN, or a reset, puts it back to off. Changing the PIN leaves it as it is.
- What is taken over the Wi-Fi stays the same: only a version with a higher number than the one that runs, signed with our key. A file from a phone still asks for the PIN, whatever the switch says, since a file carries no signature.
- The switches on that page have letters of one size, and with a long name they stand a little further right, the lines under them too.
- Spanish: shorter words on that page, so that all of it has room.

## v1.1.647 (2027-01-01)

Receive a seed phrase by sound in the web app too
- I have a seed phrase > Receive by sound shows a lock as a code. Another phone, with a wallet open in the web app, scans it and plays the seed phrase, locked; this one listens, opens it and keeps nothing of what it hears. The microphone is on only while that page is up.
- With a passphrase it shows a number to compare with your paper, as on the device.

## v1.1.646 (2027-01-01)

Small faces on his way across the glass, and circles of glass to try
- Screensaver: when he touches the edge he is startled, and in between, once each and in any order, he winks at you, yawns and blows a bubble of gum, which bursts by itself or at the edge. The web app has it too.
- Settings > General > Developer > Simulator has an eleventh setting, Glass: 0 is solid, as until now, and up to 100 a circle loses its own color and the page shows through it; its edge, its highlight and its words stay. The words change to the page's color where their own would be hard to read. It is for the Simulator's circles and the two that are held to confirm something. Not for all circles yet: each one's words and logo would have to change with it.
- The Simulator's slider is a little shorter, clear of Defaults.
- "Check your copy" in the web app too: after the words, a story or your own text are written down, it asks for three words out of them. It can be skipped.
- New seed phrases of 15, 18 and 21 words in the web app too.
- Spin a seed phrase in the web app too: the same wheel as on the device.

## v1.1.645 (2027-01-01)

With a PIN on, an update asks for it before anything is written
- Looking for a new version needs no PIN. A new version is offered with its number and date; "Update" asks for the PIN, whose page says which version it installs, and then it downloads, writes and restarts without asking again. Without the PIN nothing is downloaded or written, and the version stays offered.
- The PIN comes before the download and not between download and writing: checking a PIN takes two megabytes of memory on purpose, and the new version waits in the same memory until it is written.
- Auto update with a PIN on: nothing is installed while nobody is there. The new version is offered once somebody uses the device and nothing else is going on, and goes away again after half a minute without a touch. Software update says that an update needs the PIN.
- A file from a phone asks for the PIN first too. Without a PIN everything is as it was.
- If a look for a new version is still going on when the download is to start, the download waits for it. Until now it broke off.
- Screensaver: over a clock the line "Swipe up to unlock" and its lock stand a little higher, clear of the marks at 5 and 7, and the clock fades under them.

## v1.1.644 (2027-01-01)

The screensaver has its lock at the bottom and a small light bulb at the top
- The lock stands just over "Swipe up to unlock" now, no longer on the clock's 12.
- At the top is a small bulb in the same style, over a clock under its 12. A tap on it keeps the screen on, neither dimmed nor dark, and it stays there, lit, until the screensaver is left. Nothing of it is saved. The bulb of Settings > Display > Brightness is one of its own.
- Both come with a touch and go after three seconds, and whoever plays there goes in front of them. A swipe up that starts on one of them unlocks too.
- The line at the bottom and the room that is made for it now go together after three seconds, in the web app too.
- Settings > the lock, with Start after on Never, or with neither an avatar nor a clock on the screensaver: a dark page with only the shut lock, until a swipe up. Until now the page for the PIN came at once.
- The web app writes and lights its pages as the device does: with the same letters, Montserrat Medium, which the page brings along (writings it doesn't have, such as Hebrew, Arabic and Chinese, keep the system's); with the light from the top and no shadow under the circles; and with names, lines and circles in the device's sizes and places. Circles at its edge come as far in, and pages with words, a story or a list no longer write smaller than the others.
- New words in the web app have the device's page, three columns as large as fits, and Next at the bottom. Scan says in the middle of its ring why there is no camera; that line was cut off.

## v1.1.643 (2027-01-01)

An avatar moves more smoothly, and there is ten times more room for what comes next
- Create another avatar and the screensaver's avatars and clocks: each new picture goes straight from where it is drawn to the glass. Until now it went through the pages' own drawing first, which copied it three times on the way and kept both halves of the chip busy for about a third of the time.
- The avatar's script does about a third less work for a picture, with the same result: sums with points in space are done in one step instead of piece by piece, and what is known beforehand isn't looked up again each time.
- Settings > General > About: "waiting" under Avatar is now the time the script waits before its next picture.
- The program is 466 KB smaller: 513 KB are free instead of 47. What draws, listens or counts many times a second is still built to be quick, all else to be small. Of the 61 little pictures in each size of the letters only the ones that are shown are left, and the lists in the avatar's script are kept as plain bytes.

## v1.1.642 (2027-01-01)

USDC, USDT, XRP and Tron: see, receive and send them, on the device and in the app
- USDC and USDT are a coin each, to start with under Other coins. A swipe up or down goes through the networks: address 1 on each of them, then address 2. The page says which one it is, as "200 USDC on Base".
- USDC is there on Ethereum, Base, Arbitrum, Optimism, Polygon, Avalanche, Linea, zkSync and Solana; USDT on Ethereum, Arbitrum, Optimism, Polygon, Avalanche, Solana and Tron. These are the networks that their issuers name, with the addresses from the issuers' own pages. Copies that others put out, as on BNB Chain, aren't in it.
- The device knows those addresses itself. It makes the payment from who gets how much and refuses any other coin or network. The fee is in the network's own coin, and the page says so if there is too little of it. On Solana the payment goes in two steps as with SOL, and opening a place for a coin that the receiver never had is in the fee.
- A QR code that asks for a dollar coin gives who gets it, not the coin's own address.
- XRP: amount, receiving and sending. The send page has one more line, "Tag (if any)", for the number that an exchange gives along with its address. It is read out of a QR code and out of an address that has it inside (X...). An address that asks for a tag isn't paid without one, and the device shows the tag before signing, or "No destination tag".
- XRP keeps a least amount on each address, and a new address has to get at least that much. Both are asked of the network, and the page says so.
- Tron: amount, receiving and sending of TRX, and USDT on it, which stands second under USDT. Tron has one fee for everybody, so there is nothing to choose. Sending TRX is often free; the first payment to a new address costs 1.1 TRX more. Sending USDT takes TRX: the page and the device show the most it can take, and what isn't needed stays.
- The watch key has XRP's and Tron's address too, so show it once more. Its code is as easy to scan as before, since the coins' keys in it are shorter now. Older watch keys go on working, without these two.
- "Fee far too high": for XRP, Solana and Tron the device and the app warn of a fee far over what these networks ever ask, however large the amount is. The warning for a fee over a tenth of the amount stays.
- Check before you sign: a long fee stands under the address. "Don't sign" covered its first letters.
- My coins and Other coins show every circle in full also with all 26 coins there. Until now the last one or two stayed half outside the glass.

## v1.1.641 (2027-01-01)

Base, Arbitrum, Optimism, Polygon, BNB Chain, Avalanche, Linea and zkSync. Larger digits for the PIN, a larger avatar with the clock, and a clock that keeps its size
- Eight networks like Ethereum: amounts, addresses and sending. Each is a coin of its own with its own logo and colors, to start with under Other coins. They share Ethereum's addresses, so a watch key that is there already shows them too.
- The address page says what is on it and on which network, as "1.2 ETH on Base". Before signing and before sending, the device and the app say the network's name beside the amount, read from the number in the payment itself. A network they don't know is refused.
- Fees on them: the gas is asked from the network, so that Arbitrum's and zkSync's own way of counting is right, and a payment to an address that is a program doesn't run out. Base and Optimism take a little more for writing the payment to Ethereum: it is kept free when everything is sent, and the fee there says "about".
- A QR code that asks for an amount of ether is read in the right unit. Sending all of a long amount no longer breaks over five lines on the device's check page.
- The PIN: the digits are a quarter wider, half as much again in area, on every page where a PIN is typed. Title, dots and "Forgot?" are closer together at the top, and no digit lies on his eyes.
- Screensaver with a clock: My avatar and Random stand in front of it as large as Jonemo does, and go across the glass over it. They were a small head in the middle of the dial.
- The clock keeps one size and one place. With an avatar it shrank each time the lock or the line at the bottom came, and grew again as they went.
- The clock's own page has one pair of colors, the base pair, and Invert colors turns all of it over. Its names and dots had the colors of the page before it. Its second line says "Seconds: Hand", "Seconds: Ball" and so on.
- Settings > Display > Screensaver has a fourth row, Seconds: Jump or Glide, with a small hand that goes that way at once. It was Gliding seconds under Advanced; the setting is kept.
- Settings > Security: "No copy yet" stands on Backup, where a copy is made, and no longer on Wallets. Backup then opens with "Copy it now". With several wallets, each that has no copy says so.
- General, Display and Developer: each circle is smaller than the one before it, in even steps. General starts with Software update, About, Date & Time.

## v1.1.640 (2027-01-01)

Solana: amounts, and sending, from the app and from a device that stays offline. Create another avatar has a large Select circle
- My coins shows how many SOL an address has, on the device and in the app. Sending works in the app, normal or fast, with "All of it", and the page says when the payment went through.
- Offline signing in two steps. A Solana payment has to arrive within about half a minute of its stamp, too short for checking and holding. So the payment goes to the device first, is checked and held to sign as always, and then the device asks for the go signal: a sound of four seconds with the stamp. It signs at once and shows the code.
- The device takes nothing but the 32 bytes of the stamp from that sound. The checked payment is good for one signature and is forgotten on going back, at the lock and after three minutes.
- The app gives a second go signal only when the first has run out and the payment didn't go through. When it can't tell, it says so and offers none.
- The watch key carries the first Solana address, so an online device has to scan it again once. Older watch keys still work, without Solana.
- The app's pages for sending are laid out anew, for every coin: amount, address, fee and total no longer lie on each other.
- Create another avatar: a large circle that reaches in from the right edge says "Select", in place of the check mark. The round arrow for a random one is on the left. He stands a little smaller, clear of both, and a swipe that starts on the circle still turns his parts. The same in the app.
- Create another avatar speaks Spanish on the device too: the parts, their styles and the moves.
- Settings > General > About says where the time of an avatar's picture goes: the script, the drawing, the wait and the glass.

## v1.1.639 (2027-01-01)

With the clock on the screensaver he is smaller and all of him stands in front of it, and the stripes slide out quietly again
- Screensaver: with the clock on he is 60% of his size all the time, in his story as on his way across the glass, where nothing of his size changes any more. What comes in from outside still comes from the edge. Without the clock he is as large as before. One number in the styles, behind_size. The same in the app.
- Screensaver: the marks, the numbers, the hands and the seconds of the clock are at the very back, then come the lock and "Swipe up to unlock", and then all of him. Nothing of them shows between his parts, in his pupils or in his hands, also where the edge pushes him in. The same in the app.
- The stripe at the bottom and the one at the top show for three seconds and then slide out over their own edge, as long and as thick as they are. They no longer hop, nor spread on their way.
- One stripe everywhere: the page of the color globe and the pages with a short message draw the same one, which leaves like the others. While a new version loads, it is gone in time however busy the device is, and there is none while the device restarts.
- After an update: From, Signed and Updated are three rows that meet at the middle. From is the version that ran before, not the last one whose news were read. The news still go on from there, so none is left out.
- Settings: the open lock looks open. Its bow stands higher and is swung round one leg to the side, with the other leg in the air. At a tap it swings back, snaps down, and the lock screen comes. The lock on the page for the PIN opens the same way.
- Settings > General > About, the page after an update and Software update: one table of three columns. The names end on one line, the version, the day or how much is used begins right beside it, and the hour or how much there is in all begins on a line of its own.

## v1.1.638 (2027-01-01)

A new version says when it was released, the times of Require PIN stand on a taller wheel, and crossing the screensaver he lies right against the edge
- Software update: under "Version 1.1.N" stands when it was released, the day and the time of its signature, in the time zone and the 12- or 24-hour way of the clock here. The Software update page says it too where there is a version to be had. Lines that had no room there used to turn up on the next page.
- While a new version comes there is more room between its speed and how long it still takes, and "Swipe up to cancel" stands in two rows near the lower edge. All places of that page are numbers in the styles.
- Require PIN: a taller wheel that turns more gently, with four or five of its times in view and the one in front larger. Its two lines are short ones now.
- Screensaver: as he crosses the glass he goes 8 points further out before he turns round and is pushed in against the edge, so that a good part of him touches it. Until now it could be the tip of a hat or a bow tie alone, and the shade at the glass's edge made that hard to see; on the way across that shade no longer lies over him. The same in the app, but for the shade.
- Screensaver: the lock fades after three seconds, like "Swipe up to unlock", and a touch brings both back. He goes in front of both.
- Settings > Security: the circle of Wallets could have another page's name.
- The app's opening: the light ring grows out past the edge of the round screen and becomes the line around it. Until then there is no such line.

## v1.1.637 (2027-01-01)

The clock is there together with him on the screensaver, and the stripes at the top and the bottom leave the same way
- Screensaver: the clock is on from the start, together with Jonemo, who plays his whole show over it and crosses the glass over it too; the clock is quieter than he is. He used to stand still in it. An avatar stands in the clock as before. What was switched on or off stays so. The same in the app.
- The stripe at the bottom and the one at the top of the first page are one part now: they hop twice as the page comes up, stay for three seconds, then flow out over the edge of the glass, getting longer, thicker and softer until nothing is left. The same in the app.
- Settings: the lock stands open, and a tap shuts it. Then the screensaver comes with the shut lock, and a swipe up asks for the PIN. The lock lies on the page, so a circle that flies by passes over it.
- Settings > General > Software update: "What's new" shows again what the version that is here brought.
- "How long should your seed phrase be?": 12 words is the biggest circle and lies on the right, 24 comes next, and the others are small.

## v1.1.636 (2027-01-01)

Spin a seed has a smaller wheel under a pointer that stands outside it, and Parts shows him in the middle
- Spin a seed phrase: the wheel is smaller and keeps clear of the shaded edge of the glass. The pointer stands outside it at the top, larger, and points down at the number that counts; it still flicks at each dot. While the wheel turns, the page says "You can touch it to stop it".
- "How long should your seed phrase be?": the circles go in even shades from the page's light color to its dark one, as on the other first pages. The same in the app.
- Parts: he stands in the middle with the list slightly over him. The names come in the order in which he puts things on: Eyes, which are always there, then Eyebrows, Mouth, Beard, Eyelashes, Nose, Cheeks, Glasses, Hair, Hands, Holding, Tie, Shirt, Pants, Shoes, Ears, Hat, Headphones. Eyebrows and eyelashes are two lines. His hands show on the page. For another avatar the line for the neck has the name of what it wears. The same in the app.
- "On paper, always": the switch is on and can't be turned off, and has a color between the page's two that says so; a tap shakes it.
- "Password or PIN?": "With a password, it's more secure, even if someone finds the card", and the same plain words about a PIN.

## v1.1.635 (2027-01-01)

Buttons follow the finger at once again, and a lock in Settings locks the device right away
- A circle moves with the finger from the first touch and can be thrown, as before 1.1.633. A swipe up goes back where it starts in the strip at the very bottom of the glass, over a circle too; anywhere else the circle goes with the finger. The same in the app.
- Settings: with a PIN on, a lock in the middle of the page locks the device at a tap. The circles keep clear of it. A wallet that is only in working memory stays there, behind the lock.
- After a first PIN, a page asks how long after going to sleep it is required: Immediately, 30 seconds, 1, 2 or 5 minutes, 30 seconds to start with. On Require PIN the lines no longer lie on the wheel.
- A PIN for a card that is easy to guess gets the same question as the device's own, "Pick another" or "Use it". The switch Easy PINs is gone.
- Screensaver: crossing the glass he touches the edge with what is drawn of him. His eyes used to shut as he touched, so at some places a gap was left; they stay open, and his outline is taken again while his face moves. The same in the app.
- Screensaver: about 20 seconds of his story, then about 10 across the glass, in place of a crossing after every new part.

## v1.1.634 (2027-01-01)

Setting a PIN takes seconds again, and Software update lines up at the middle
- "Hardening your PIN" waited up to 20 seconds for a part of the memory that it held itself. It no longer does: about 4 seconds, and with a first wallet the PIN isn't worked through a second time. Where the speech or a new version still has that memory, it waits for it once and no longer than 4 seconds; then the page says so and can be tried again, and never makes a weaker lock. The ring fills by the rounds that are done and is never full while work goes on. A locked copy on a card is made the same way.
- Software update: a name ends at the middle of the glass, and what belongs to it, a switch, a version or a time, begins there; so does the page after an update. "Check for updates" is called "Auto check", so that it has room.
- My coins: the sheet at the top has the page's two colors the other way round, and so has Other coins under it.
- The microphone stands on the right of a field and the eye on the left, on every page where something is typed or spoken.
- Going back from newly made words asks "Delete these words?" first; a poem, a story and a text of one's own ask too. In the app as well.
- With two circles to hold, the page says what goes before they come, and then has only a few words under them: "Skip the check?", "One mistake loses everything."
- Whatever bounces or falls turns round at the real edge of the glass, from one place in the code.
- A copy on a card: "With a PIN" leads to the PIN at once, and its page says that a computer can guess a PIN fast and a long password is safer.
- Settings > General > Advanced: Easy PINs, on for now. Off, a PIN like 123456 is refused.

## v1.1.633 (2027-01-01)

A swipe goes to the page even where it starts on a button, and the first setup asks in plainer words
- A quick swipe that starts on a round button is a swipe of the page: up from the bottom goes back. The button stays where it is and isn't pressed. It is picked up once the finger has rested on it for 0.3 seconds, and can then be carried or thrown as before. In the app too.
- Spin a seed phrase: the wheel could stay out of sight when memory was short, while its number went on. It now takes a third less memory, most of it in small pieces, what is only kept to be quick gives way to it, and if there still is none, a plain wheel is drawn and the other one comes as soon as it can.
- While that wheel is too fast to be read, blurred numbers roll through the place of the number, the way the wheel goes, and pass into the real ones as it slows down.
- Its page before asks "How long should your seed phrase be?" and says how the wheel picks the words. Going back after the first spin asks first, and Keep spinning goes on with every spin that counted.
- The first setup, "Where will you keep a copy?": a switch before each line, paper's always on, and a second one, Locked, beside the device and the SD card once they are on. Without it the device keeps the seed phrase without a PIN and doesn't ask for one, and the card gets a copy that isn't locked. The line under them says what the row tapped last means.
- With Locked on, the card's page asks "Password or PIN?" and nothing else. Its page about a PIN no longer speaks of a PIN for the device, which there may not be yet.
- The page about going online asks "Should this device go online?" and answers it with No and Yes, each in two lines; one arrow unfolds one text about both.
- After the words are written down: "Check your copy" and "What is word 6?".

## v1.1.632 (2027-01-01)

A held circle counts down on its own page, and the seed phrase is explained anew
- Two circles that are to be held: while one is held, the page stays as it is, with its words and the eyes. A ring fills up round the finger and a small disc on it has the seconds left, where it covers least. The other circle goes on moving and bounces off the ring. Before a reset, before deleting a wallet and for the lighter questions, in the app too.
- The first page after a reset: the circles 1 to 4 are larger, of one color, fall in, bounce and come to rest at the bottom like every other button. Each tap starts the ten seconds again.
- I have a seed phrase: the circles say what they do, "Type 12 to 24 words", the largest and on the right, "Type my own text" and "Receive by sound", and so do the lines that come beside them. The app has Type my own text there too. The page behind Receive by sound says that the phone plays the sound and nobody has to speak.
- "Create avatar" is named "Create another avatar". A swipe sideways goes one part further, never more, and takes the same way as a swipe up or down; a tap on a name still goes straight there. A check mark on the left puts this avatar on the screensaver, and is pale once he is there.
- Settings > Avatar > Parts shows only what the chosen avatar has; with Random, all of them. A tap on a name counts from a little further off.
- What is a seed phrase?, in the first setup: an arrow before the heading unfolds the long text, in place of the line Tell me more; a tap on the heading or a swipe up folds it. On the page about going online each of the two headings has its own arrow and its own text.
- The texts on that page are new: what the words open and who can spend with them, then how the words become a seed, the seed the private keys and each of them its public address, and that it only goes one way.
- The setup asks "Where will you keep a copy?".
- A check mark has no circle round it any more. One that isn't chosen is there as a trace, and a tap draws it in full ink, on every page that has them, in the app too.
- Text that scrolls in the curved view is wider: three to four words a row, in the middle nearly from edge to edge, at the same size.
- Date & Time: AM and PM are larger, and the time and the time zone stand with even room around them, with 24-hour and without.
- Passphrase: where one is added, the page says that the coins are lost with it, in the app in all its languages.

## v1.1.631 (2027-01-01)

A stripe that hops shows the way back, and Spanish is on the device
- The bar at the bottom of a page shows for a third of a second after the page came up, hops up twice, the second time half as high, and fades. Under a finger that swipes up from there it is back at once and goes along a little. It still is a plain bar; Solid, on which circles lie, doesn't hop, and with Fades off it stays after the two hops. The same in the app.
- Spanish: 1.1.630 was built without it, since three new lines of What's new had no Spanish yet. Now it is there, in the first setup and under Settings > General > Language, and a release stops when a language would be left out.
- The first setup's page about going online: no word beside "Offline?" any more, the text under it says "Called a cold wallet. Another device goes online, this one only signs. The most secure way."

## v1.1.630 (2027-01-01)

Every button falls and can be moved, and holding a circle shows how long
- The device has a second language, Spanish: every text of it, the letters with their accents included. The first setup asks for the language on its second page, and Settings > General > Language changes it at any time. Seed words stay English. In the app the same page is a wheel with the languages it has.
- Every round button falls in from the top, comes to rest at the bottom and can be carried or thrown, the one on Reset too. So does a page's only button, as Next, Update now, OK, Preview or Choose, which was a fixed area at the bottom edge until now; only under a keyboard that area stays. Those beside a QR code, the PIN's digits and the two circles of a question that are held stay where they are.
- A text that is too long for its page keeps its size and scrolls in the curved view that fades at both ends, in place of smaller letters. Pages on which something is chosen still show all of it at once.
- Settings > Display > Screensaver: the clock is chosen on a page of its own, one of five at a time, sideways, Random last. It fills the glass there, exactly as on the screensaver; its name and the marks that say where a finger goes lie softly over it, for two seconds after the page opens and after each touch.
- On that page a finger up or down changes how the clock shows its seconds, at once: none, a ball, a ring that fills up, a hand. The name at the foot says both. The row With seconds is gone from Screensaver; what was chosen there stays.
- Settings > Avatar > Parts: the wheel is more than twice as high, with larger marks, and a tap takes the nearest part.
- Typing a seed phrase one has: Growing keys, on Advanced, is off at first. Every letter keeps its size and its place, and those that can't come next are only a trace. Switched on, the possible ones grow as far as their neighbors leave room, the others stay readable, a little smaller and paler, in one motion. In a text of one's own all letters stay as they are.
- A poem or a story has the whole page: no name over it, one row under it with Another, and in the app Copy. "Tap a word to change it" comes in that row over the first three, and what another tap does once a word is marked; both go again after a few seconds. A longer one turns in the same curved view, and a marked word comes to its middle.
- The first page after a reset asks to tap four small digits, 1 to 4, in that order, in place of holding one circle. One stands at each side of the glass; where exactly and which circle has which number changes with each setting of the screen and after each wrong tap.
- Settings > General > Advanced > Send crash reports, off at first and only while Jonemo is being made: after a crash, the next time the device is on Wi-Fi anyway, it sends its version, the page's name, the cause and the place in the code, the task, how long it had run and how much memory was free. Nothing typed or shown, no Wi-Fi name and no number of the device. install.jonemo.com/crashes.json lists them.
- The device also starts again, and notes where, when its touch or its picture tasks stand still for ten seconds.
- Two circles that are to be held, as before a reset: while one is held, a large ring fills up round the finger, and "Keep holding" with the seconds left stands large on the side where the finger isn't. Nothing else shows meanwhile; let go early, the page comes back.
- Settings > General > About: the version leads to Software update, and a swipe up from there back to About. In the app it is a way to the newer version while one is ready.
- Settings > General > Advanced: Glow is gone. The bottom bar and the one at the top of the first screen are always plain; Solid and Fades stay.
- About: the line with the avatar's pace is named Avatar again.
- The first setup's page about going online has two headings that carry the question, "Online?" and "Offline?" with "Cold" beside it, and under each what it means in a line or two.
- Tell me more, on that page and on What is a seed phrase?, is a link under the short text: a tap unfolds the whole story in its place, and it scrolls there while the circles at the bottom stay. A swipe up folds it again, the next one goes back. The story about the seed phrase begins with four short sentences in larger letters: "Your words make a seed. The seed makes your private keys. The keys make your addresses. Change one word, and everything changes."
- First setup, Date & Time: the hour and the minute stand in their places from the start, no longer with the colon through the hour.
- Web app, a new text of one's own: an emoji in it can't be used, and the page says so; other signs that the device's keyboard lacks can, with a line that the device can't type them yet. Both read the letters from one place, the keyboard's layers in shared/styles.js. An existing text opens with anything in it, and every text gives the same seed phrase as before.
- Web app: many phones type a curly quote or a long dash in place of the plain one, which gives another seed phrase. In a new text they turn plain as they are typed. Where a text is opened, and under a passphrase, a switch takes the plain ones, on at first; switched off, the text counts exactly as it stands.

## v1.1.629 (2027-01-01)

Create avatar no longer runs out of memory
- Fixed: after some swipes and changes, Create avatar could stop with "Not enough memory, restart the device". The page put away what it no longer needed too late, and words it had used up, like the colors between two colors, it kept until it was closed. Both go now as soon as memory gets short.
- The avatar and the clocks take 320 KB less memory while they move.
- Should memory still run short, the page lets go of all it has and starts over by itself. Its last picture stays on the glass meanwhile and the avatar is kept as it was. Nobody has to restart the device.

## v1.1.628 (2027-01-01)

Screensaver and Advanced on one page each
- Settings > Display > Screensaver is one still page of four even rows: Start after, Show avatar, Show clock and With seconds, each with its wheel at the right, which grows in when its switch goes on. Preview at the foot starts the screensaver at once, and a touch ends it.
- The avatar has a page of its own, Settings > Avatar, with Create avatar and Parts.
- Settings > General > Advanced holds every switch on one page, with no circles. Solid, Fades and Glow stand side by side under Bottom bar and are pale while it is off. The page Bottom bar is gone.
- Settings > General > Developer has only circles: what was on Tools stands right there. Tools and Word list are gone.
- A swipe that starts at the bottom edge only goes back: a wheel under the finger no longer turns with it, however the swipe ends.
- Fixed: while the screensaver was waiting for memory for its first picture, every touch was lost, for up to 12 seconds. A touch now ends the waiting and works on the page.
- Every wheel magnifies what stands in front.
- The names on small circles stay clear of the circle's edge.

## v1.1.627 (2027-01-01)

A way back from every live page, Advanced and Developer stand beside each other, and a clock has its page's own colors
- Settings > General has two circles in place of one. Advanced is what may end up in the app: Bottom bar, Word list, Capitals, Growing keys, and in the web app Double-tap zoom and Size on screen. Developer is what is purely an experiment: all that was in Extras, and Tools with Simulator, Sound, Update times and Frame rate. Extras is gone as a page. The switch Developer options in Advanced hides Developer, and the one line in shared/menu.js, "testing", takes it out of the final version
- The clock on the screensaver stands on the page it comes over, and was always drawn in the base light blue, hardly to be seen on a light page. Now its hands, numbers and seconds, and Jonemo's eyes in it, have the page's own second color, on light and dark pages alike
- The seconds are named Off, Ball, Fill and Hand
- A page that a script draws, as Screensaver, Seconds, Parts and Create avatar, could leave too little memory for the two pictures that a swipe back needs, and then the swipe did nothing: no way back but a restart. Now such a page stands still and gives its memory back for the way, and without any the page before comes up at once
- "Seed phrase" is the words and "seed" only the 128 characters that are made from them, in every text, in the web app and on the device, in all languages. "Listen for seed" is "Listen for seed phrase" and "Spin a seed" is "Spin a seed phrase"
- What is a seed phrase? > Tell me more has all five steps: seed phrase, seed, private keys, public keys, addresses, and that it only works downwards
- Nine languages still had older names for the device in 23 to 25 texts each
- Security: the two switches stand further apart, since "Save seed phrase" takes more room
- Why is Jonemo safe? and the page behind Tell me more have letters and spaces as they are, and each row in the middle and as long as it is. A text of one's own keeps its straight edges on both sides
- A switch shows what it changes. Flat look, Invert colors and Capitals: the circles come back a little smaller and grow. Show avatar and Show clock: what the screensaver shows now grows in. Bottom bar: it fades away when it is switched off, and comes in anew when it is switched on or gets another look
- Settings > Display: four switches stand as three and one in the middle, in place of two and two, so that no circle lies on their names any more

## v1.1.626 (2027-01-01)

What is only there to try things out has a page of its own, and a switch visibly moves what it changes
- Settings > General > Advanced has two circles now, Extras and Testing, and a switch, Testing options, that takes the page Testing away and brings it back. What was set there goes on working while it is hidden. On Testing: Capitals, Growing keys, Frame rate, Double-tap zoom, Size on screen, Simulator, Update times, Sound, Word list, and Bottom bar, a page for its four switches. Extras keeps what there is to play with
- One line in shared/menu.js, "testing", says whether the page and its switch are there at all, in the web app and on the device. The final version has it false
- "On another device" where it said "On my phone", and the same in every text and language where a tablet or a computer does as well. Where the camera of a phone has to scan a Wi-Fi code it still says phone
- Date & Time is one page that moves and no longer two that take turns. 24-hour: AM or PM shrinks away and the time takes its room, and grows in again when the switch goes off. Summer time: the hour rolls on by one, or back. Set Automatically: the numbers beside the time fade away and it gets larger, and the other way round. When the time jumps, as when Wi-Fi brings it, the hour and the minute roll there
- In the web app too the circle Testing falls in, and the others make room
- Settings > General > About: Why is Jonemo safe? is underlined and opens a page of its own with the text, which turns like every long one, in the web app too. It opened in the page itself before
- The web app's About showed an old date as Released since 1.1.604; it is the version's own again

## v1.1.625 (2027-01-01)

The screensaver's page shows the screensaver itself, wheels stop at their ends, and the bulb gives way to a turn
- Settings > Display > Screensaver is a live page: what the screensaver will show goes on it all the time, and three seconds after the last touch the name, the wheels and the circles slide out and it has the whole glass. The next touch brings them back and presses nothing. Two rows, each a switch with its own settings beside it: Show avatar, who it is and after how many seconds the screensaver starts, which stays with the switch off, and Show clock with which clocks. A wheel whose switch is off is gray
- With both on whoever it is stands in the clock all the time; they took turns before. With both off the screensaver never starts
- Seconds is such a page too: off, a ball, a filling circle or a line, and Glide, whether it goes evenly or jumps. So is Parts, a wheel with a check box at each name beside the whole avatar
- New, Settings > Display > On every page: Jonemo's eyes, those of My avatar, the time in small digits, or nothing. Show avatar did this too until now; what was chosen is carried over
- Brightness: with the bulb on the three times are wheels that stand on Never. Turning one puts the bulb out, and the other two roll back to what they were. Turn off QR after has Never as well, and all three on Never is the bulb. The line under them says what the light does: it dims, goes off or stays on
- A wheel with a first and a last value stops there, gives a little and springs back, and the upright line between the two is gone. Hours, minutes, days and months still go round
- Check boxes: a faint ring with a pale name; chosen, the ring is lit and a check mark draws itself in it
- An avatar in the clock on the device is its head again, cut out in a circle: the device had stopped cutting

## v1.1.624 (2026-12-31)

The screensaver has a time of its own, and brightness is a wheel that goes down to 1%
- Settings > Display > Screensaver: Start after, 20 to 120 seconds or Never. It has nothing to do with the light any more: the screensaver comes at Dim screen and Turn off screen at Never too, which it did not before, and with the bulb on. A screen that goes dark waits until it has played for ten seconds
- With Show clock on while the time isn't known, that page says what to do: Set Date & Time first
- Brightness: Screen brightness is a wheel like the others, 1, 2, 3, 4, 5 and then in fives to 100%, and the light goes along while it turns. A value between two steps goes to the nearest one. A dimmed screen is always darker than before, at 1% too
- Require PIN counts from the light going down or off as before, and where neither ever happens from the screensaver
- The web app: Start after on Screensaver takes the place of Sleep after on Brightness
- The clock comes about eight seconds into Jonemo's show; its first turn took over 30 seconds, and a screen that went dark before that never showed it. An avatar's or a clock's page has 12 seconds to come up, not 4, and a tip that still talks gives way to the screensaver
- Every check box is now a bold check mark with nothing round it: an outline until it is chosen, then filled. On paper, always is filled and gray

## v1.1.623 (2026-12-31)

The first setup asks where the seed phrase is kept, the wheel of Spin a seed is easier to read, and Screensaver is under Display
- Create a seed phrase, the first time: a page says what a seed phrase is, one tells words, seed and keys apart, and one asks where it will be kept, with switches: Paper, which is always on, SD card and Device memory. With Device memory comes the PIN. With the SD card the words go on it, and it is asked for at the next start; until it is there nothing else waits
- Settings > Security: Save seed to device memory and Save seed to SD card, two switches
- Spin a seed: all the numbers in one row, each on its side and larger. The pointer is shorter, its tip just past the pegs; each peg bends it, and it springs back as the peg passes, which is when the number changes
- Settings > Avatar is now Settings > Display > Screensaver, with all it had. Create avatar and My avatar keep their names
- About, and the page after an update: day, month, time and size each stand in a column of their own
- General > Advanced: Glow, off at first, draws the bottom bar and the one at the top of the first screen as light; off, they are plain lines. Frame rate is under Extras
- Brightness: Dim screen after, Turn off screen after and Turn off QR after; "Never" is written smaller
- Software update: Last checked, and the date with its time on a line of their own; smaller circles and more air between the lines
- A date, a time of day, a version and a number with its unit are never broken over two lines (main/one_line.c)

## v1.1.622 (2026-12-31)

An update comes down whole before anything is written, and the switches under Advanced stand in a list
- Software update over Wi-Fi: all of the new version comes into the memory first, on one line, and is checked there against its signature. Only then is it written, with the Wi-Fi's line closed. The page says Downloading, then Writing, then Restarting, and each of the first two goes from 0 to 100%. Until the writing begins, the version in the other half of the memory stays whole
- For that it borrows the memory that looking at a PIN needs, and gives it back at once when somebody types one. Where there is too little free, the download and the writing take turns as before
- General > Advanced: the switches stand one over the other. Solid and Fades stay there while the bottom bar is off, pale, and light up when it is turned on. Last download is named Update times
- Reset and the other two circles to hold: "Hold one circle for 5 seconds, then the other"
- The first page of the setup asks "Can you see this?"
- The install page: one line for each version, the date beside the time, in a wider table
- tests/host/newer: the memory that is borrowed, asked for and too small

## v1.1.621 (2026-12-31)

A spoken word can be tapped for others that sound like it, and an update can be had without staying online
- A tap on a word you spoke picks it and offers up to three others that sound like it, in the place of the space bar. One more tap puts one there, a second tap on the word itself puts the caret in it.
- What was heard as no word at all is written as the English word it was most likely meant to be. For that there is a list of about 50,000 words on the device; nothing is learned from your text.
- After a pause the words before it still count, so the next ones are understood better.
- Without Wi-Fi, and with a wallet on the device, "Check now" first says how to update and stay offline: reset, go online, update, and reset again, then enter your words from paper.
- The versions stand in a grid again: version, signed and installed. The newest one shows, a tap opens the others.

## v1.1.620 (2026-12-31)

When Jonemo keeps crashing it gets out of it by itself
- Three crashes in a row on a version that came lately: Jonemo starts the version before again, which lies whole in the other half of the memory, and says so once. The one that crashed is passed over until a newer one is out; from Software update it can still be put on by hand
- Where there is no version to go back to, or the one before crashes too, the next start is a page of its own with two circles: Reset settings and Not now. It comes before anything else is opened, with the settings left aside, so that what crashes can't stop it
- Reset settings puts the look, the avatar, the clock on the screensaver, the brightness and its times, and the numbers under Advanced back to their defaults. The seeds, the PIN, its count of wrong tries and its lock are never touched, and neither are the wallets' names, the Wi-Fi, the time and how updates come
- A crash is an error or a standstill, not a power cut, a power dip or a restart that was meant. Ten minutes without one, and the count begins anew
- A version that writes the seeds another way says so to the next one, and then there is no going back to what couldn't read them (none does so far)
- main/safe.c, and a test of it that runs on any computer: tests/host/safe/run.sh
- Use Wi-Fi: "get software updates on its own", in rows as wide as the glass is there

## v1.1.619 (2026-12-31)

Likely letters grow in place, two circles to hold, and a bottom bar that can be off
- Growing keys (General > Advanced, now on at first, before: Moving keys): no letter moves any more. On the words' keyboard the letters that can come next get up to half as large again, in a text of one's own the four likeliest up to a quarter, each from its own middle and never so large that two touch. Where a press counts is as it was
- Reset, deleting a wallet, and the questions that can't be undone: the two circles go over the whole glass, over the words too, and are a little smaller. Each is held, one after the other, and a ring in it fills up: 5 seconds for a reset or a wallet, 2 for the lighter questions. Let go too soon it starts again
- General > Advanced: Bottom bar is a switch; Solid and the check box Fades are there only while it is on. Off, nothing is drawn there, and the swipe up goes back all the same
- "Swipe up to go back" on Settings shows twice in all, also when the first steps were left half way
- What's new: each row is as wide as the glass is there, and a sentence only breaks when it doesn't fit
- Web app: Seconds comes and goes at once with Show clock

## v1.1.618 (2026-12-31)

The avatar and the clocks run steadier and quicker, and the first swipe up counts
- Of each picture of the avatar or a clock only what changed since the last one is drawn, and only those rows go to the glass. Checked against whole pictures: no point differs. Standing still or under a finger that is 30 to 40 of 100 points, a clock 2 to 7
- Measured on a desk computer, the same pages before and after: Create avatar takes about a quarter less work for a picture, a clock a twentieth of what it was
- Create avatar: while a finger slides, he stands still and only the part that changes moves. The row at the top lies on the page with a shaded edge and a shadow, like the row of coins, and with Moves it stays four seconds after a touch
- Screensaver: a swipe up leads back the first time, whether the glass is lit, dimmed or dark, and he no longer waves before the page is there. A tap still only brings the words. The web app does the same
- The Avatar page takes the head it showed before off the page when another one is picked, and a clock on the screensaver no longer opens over a page that is still running
- About has a line for the avatar or the clock that was on the glass last: pictures a second, and the work for one of them in ms

## v1.1.617 (2026-12-31)

The restarts with an avatar or a clock on the screen are gone
- The avatar, the clocks, Seconds and Create avatar all run on one script, and its first step wanted more stack than it had: 31.7 of 32 KB for its tables alone, so whether it went well was a matter of luck. js2cpp.mjs now makes long tables piece by piece, and the whole start takes 10.5 KB
- The script always leaves 400 KB of the memory to the page, the glass and the radio, and with little free it looks for what is no longer in use four times as often. At its fullest the screensaver now has 420 KB left, where it was 140
- What draws the avatar leaves more of the fast memory to the radio

## v1.1.616 (2026-12-31)

The way from Create a seed phrase to Home is shorter, and Home shows the next step
- Spin a seed: a finger put on the running wheel stops it in the same picture, and the number under the pointer counts. A swipe lets it run on as before
- The setup ends once the words are written down and checked: All set, and then Home. The watch key and signing both start from Home
- Home with a seed: the biggest circle lies on the right and is the next step. For a seed made here that is the watch key until it was shown once, and then signing. For a seed brought here it is signing
- The home bar, where it is see-through, is a light now and no thing: a thin line with a soft halo, no edge and no shade. It shows for one second and goes out softly in one and a half, on Jonemo and in the web app. The solid one looks as before
- The page with the words says "Keep these words secret." further from the sign for others; the check asks "Written down? Then what is word 3?"
- One way to be sure of everything that can't be undone: skipping the check, going on without a copy and erasing a copy on the card have the two bouncing circles of Reset in place of a hold
- The number of a seed is shown only where nothing else tells a typo: with a passphrase, and for a seed from a text of one's own, a story or a poem. It says what it is for. Seed words check themselves and go straight on

## v1.1.615 (2026-12-31)

Create a seed phrase, and a wheel that shows how it turns
- "Create a wallet" is "Create a seed phrase", "I have a wallet" is "I have a seed phrase", and "On the device" beside "On my phone" is "On this device", on Jonemo and in the web app, in all its languages
- Spin a seed: a swipe up over the ring turns it the other way and no longer goes back; back starts only at the home bar itself, at the very edge (shared/styles.js spin edge)
- The flying wheel is drawn turning no faster than the eye can follow: 48 degrees from one picture to the next and 1,500 degrees a second at most (main/spin_wheel.h spin_seen). How it really turns, where it stops and what goes into the seed are as before, and on the way down the drawn wheel is where the real one is before a number can be read

## v1.1.614 (2026-12-31)

The first page's circle bounces like a ball, and a reset asks for two taps in place of a hold
- Can you read this? looks like every other page: its name at the usual place, the glass's edge and its shade, no ring that runs down; the words say when the other setting comes
- Its circle goes straight on and bounces off the edge and the words, each time another way and at another pace, and it turns up somewhere else with each of the two settings. Holding it still keeps the setting that shows
- Reset, in the web app too, and a wallet's Delete: two circles of two sizes and shades bounce about, and both are to be tapped. A tapped one stands still with a check mark; without the second tap within 5 seconds it starts again. The countdown that can be called off stays
- One piece moves them all: main/roam.c on Jonemo, js/roam.js in the web app, numbers in shared/styles.js roam. The circle on the pages that are still held, the SD card, the copy and the quick check, moves by it too
- An update's progress goes on evenly. The file still comes half a megabyte at a time, but what has come and what is written are now counted together, each by the time it takes, and the page moves at the average pace, never back

## v1.1.613 (2026-12-31)

Long texts turn like a scroll, while typing and on the page to read them, on Jonemo and in the web app
- The row in the middle faces the reader; the rows over and under it lean away, smaller and paler, clear of the eyes and the keys. The caret's row is always in the middle, and a finger or the wheel turns the text
- Every row is as wide as the others: the room that is left is shared between its letters and words. The row being typed, the last row of a paragraph or poem line and a row that would need too much stay as they are. The text itself never changes
- A tap, the caret and a picked word go by the letters where they stand. One piece draws it: main/scroll_text.c on Jonemo, js/scroll-text.js in the web app, with the same numbers from shared/styles.js scroll_text
- In the web app a text in a script whose letters join, or that runs from right to left, looks as before

## v1.1.612 (2026-12-31)

The page after an update shows whole sentences, and the date can be set at the first setup.

- **What's new** is a list of sentences, and each is there whole: one that is wider than the glass goes on in a second row, measured as it is drawn, not by its number of letters. Before, some sentences were spread over two or three entries, and the page showed only the first one.
- What has no room as a whole isn't shown, and more short ones have room now.
- **Settings > Wi-Fi**: a long network name gets smaller letters and then a second row, in place of three dots at its end. A line that waits, such as "One moment", does the same.
- **Date & Time** at the first setup: with Set Automatically off the date can be tapped there too, and its page leads back to the same page with its Next.
- **AM and PM** are small beside a large time everywhere; with Set Automatically on they were as large as the time.
- **Use Wi-Fi?** says first what offline means: "cold", the key never touches the online device that you sync with; then what Wi-Fi brings.
- **The last row of a page's words** could lose its feet at the edge of its own room. It never does now, on any page.

## v1.1.611 (2026-12-31)

One's own avatar and Random's go across the glass on the screensaver too.

- **After a dance, a prance and a jump** the picture comes close to the head, which gets small, sets out and bounces off the edge like Jonemo. Then all of the avatar is back and goes on with the next dance.
- **The edge** is touched by whatever is really there, a bun, a hat or a shoulder, and that part gives like rubber. The eyes shut at the bump and look where the head goes.
- The clock waits until the avatar is back, and at the full hour the way across is cut short.

## v1.1.610 (2026-12-31)

On the screensaver Jonemo goes across the glass now and bounces off its edge.

- **Between his numbers** he gets small, sets out like a ball on a pool table, and bounces about for some fifteen seconds; then he comes back to the middle and goes on. It happens once with every part that has come in: first with only his eyes, later with the cap, the bow tie and the headphones.
- **The edge** is touched by whatever part of him really gets there. That part gives like rubber and swings back, and the angle and the spin come from how he hit it. He blinks at the bump and looks where he goes.
- A touch and the swipes that wake him work wherever he is: he comes back to the middle first.
- The clock takes its turns over him as before.

## v1.1.609 (2026-12-31)

The small eyes on every page are those of one's own avatar.

- **With My avatar chosen** in Settings > Avatar, the eyes at the top of the pages, on Home and in every message are the ones made in Create avatar, in their own color: all fifteen kinds, from Rings and Lashes to Cat, Stars and Hearts. They look about, blink and fall asleep like Jonemo's.
- They change as soon as Create avatar is left. Jonemo and Random keep Jonemo's eyes, and so does the pointing hand.
- An eye whose color can hardly be told from the page gets a line round it.

## v1.1.608 (2026-12-31)

Create avatar moves like the coins page.

- **The row at the top** picks the part: a swipe sideways, or a tap on a name, goes from Body, Face and Hair to Shoes, Holding and Moves, past as many as the swipe is strong. The names beside the chosen one stand there smaller.
- **Up and down** changes the chosen part. The line under its name says which kind it is and of how many, like "Windblown · 1 of 28".
- **Style, Length, Size, Color** at the bottom say what up and down changes. Every part begins with Style. The slider and the colors stand upright at the left now, so that they move the way the finger does; a tap on them works too.
- Person, the first in the row, brings somebody new with every swipe, and the ones before on the way back.

## v1.1.607 (2026-12-31)

The screensaver shows the time, with five clocks.

- **Show clock** is a switch of its own beside Show avatar, in Settings > Avatar. With both on, the show and the clock take turns: the clock opens over it like a circle, stands for about twenty seconds, and closes again. With Show avatar off the clock is there alone. The page shows the time under the avatar.
- **Which clocks:** Analog, Digital or Random, on a second wheel. There are five: his two hands show the time, a plain clock with his eyes in the middle, two balls that go round, digits as large as the glass, and one where he juggles the digits. Each comes with Jonemo, one's own avatar or somebody new.
- **The full hour:** shortly before it the clock comes, and he juggles until all four digits have turned over in the air.
- **Seconds** is a page of its own, with a live clock beside the wheel: None, Jumping ball, Gliding ball, Filling circle or Line.
- The digits go to 12 or 24 as in Date & Time, in the web app as the browser has it. Hands always go round in 12. On the device the clock needs a time that is set.

## v1.1.606 (2026-12-31)

Settings > Avatar says who comes with the screensaver, and what he has on moved to a page of its own.

- **Who it is:** Jonemo, My avatar or Random, on a wheel beside him. My avatar is the one made in Create avatar, which opens by itself when there is none yet. Random is somebody new each time the screensaver starts. He stands beside the wheel as he will come, small and alive.
- **On the screensaver** My avatar and Random come with all of themselves, on a light page of their own, and go through their moves one after another: a dance, the prance, a jump.
- **Parts** is one page with sixteen boxes in two columns, and nothing to scroll: Hair, Eyebrows, Nose, Mouth, Beard, Cheeks, Ears, Glasses, Headphones, Hat, Shirt, Neck, Hands, Pants, Shoes and Holding. They count for the avatar that is chosen. A box that he has nothing for is grey. The eyelashes go with the eyebrows, and Hands is new for Jonemo: without them his show plays with none.
- **Create avatar** gives the page it was opened from its colors back.

## v1.1.605 (2026-12-31)

- **A text of one's own:** a word that is tapped on the page that shows the whole text comes back picked at the keyboard, with its two colors the other way round. What is typed or spoken next takes its place, and erase takes it away. A tap elsewhere, or moving the place of the next letter, only lets go of it. A comma or a full stop beside the word stays where it is.

## v1.1.604 (2026-12-31)

The keyboard for seed words.

- **Every tap counts:** the whole area of the letters belongs to those that can come next. A tap types the closest of them, in any direction and at any distance, the rows above and below too, and of two about as close the likelier one. Until now a letter that no word has there gave its room only to its own row, and not far. A letter that can come next is always typed by a press on itself.
- **The other letters** are fainter still, a trace.
- **A whole word** that stands in its row is no longer offered over Next. While other rows wait, a short word that longer ones begin with still is, as the way on to the next row.
- **A wrong word** is named on this page already: with every row filled and the words no seed, "A word isn't right" stands over the button, and the button is Check words, which leads to the page with all of them.
- **Going back** asks first, and says how many words would be deleted: Keep typing or Delete. A text of one's own asks the same way. With nothing typed it goes back at once, and from any row, not by way of the last one.

## v1.1.603 (2026-12-31)

- **Date & Time:** Set Automatically stands right under the page's name, and the date under it, over the time, since the switch sets both. In Settings and in the first setup alike.
- **Seed words:** the letters that no word has there are only a hint now, so the ones that can come next stand out at once. Every letter keeps its place.

## v1.1.602 (2026-12-31)

The bar at the bottom that says that a swipe up goes back.

- **Bottom bar**, in Settings > General > Advanced, is Solid or See-through. See-through, which it is to start with, it lies over the circles, and they stand at the foot of the glass whether it is there or not. Solid, the circles rest on it, and roll down when it goes.
- **Fades**, beside it, is on to start with: the bar shows for three seconds after a page came up and is then gone until the next page. A swipe up from the foot goes back all the same. Off, it stays.
- **A choice between words** is drawn like the switches beside it, and the grey under the chosen one is as long as its word.
- **General:** Advanced is the smallest circle on the device.
- **Speech**, the page that measures it, moved from Advanced to Extras > Sound, beside the microphone it uses.

## v1.1.601 (2026-12-31)

Typing the words of a seed, and where Advanced and Extras stand.

- **Seed words:** the pad under the keys is gone. The rows over the keys turn under a finger, and at the foot stands Next, as on the other pages where something is typed. It is pale until every place has its word. After the last word the page stays, so that all of them can be looked through first. The large list of the words, and its switch Pad list, are gone too.
- **The X beside a word** empties only the row it stands in. In an empty row an arrow stands in its place, which leads to the row above and takes nothing away. A row that was emptied stays empty, and typing goes on with the next empty one.
- **Your own text:** the pad under the keys stays as it was, small, and moves the place of the next letter. The space bar, held, still brings the large one until it is let go. A swipe up from the very foot goes back a page, here and with the seed words.
- **Settings:** Advanced is in General, as its last circle, and Extras is in Advanced. The first page of Settings has one circle less.
- **I have a wallet:** "Seed by sound" is called "Listen for seed", and the page behind it says "Scan, then play on your phone".

## v1.1.600 (2026-12-31)

Pages with Next at the foot, one place for every page's name, and the word list.

- **Next:** on Date & Time in the first setup the date lay behind Next. The date now stands right under the page's name, in Settings too, and everything on the page ends above the button. The page that shows all the seed words once more lost its line "Tap a word to change it", whose second half was behind Next. A tap on a word still opens it to type anew.
- **Your own text:** the page after Next is there to read. It has only the text and the button, and a tap on a word still leads back to the keyboard.
- **One header:** the name of a menu page stands at one height and in one size on every page, with circles, switches or wheels. Before, pages with switches and Brightness had it closer to the eyes.
- **Word list:** each letter keeps the place where it was left, so going from B to C and back shows the same word of B again. The next word of the seed starts at the top of every letter. Words get blurred toward the left and right edges, until one only sees that something stands there.
- **After a PIN is set:** "If you forget it, you have to reset the device. Then only your backup can restore your coins." The first setup asks whether to keep your wallet on the device after a restart, not your seed.

## v1.1.599 (2026-12-31)

The device ran out of memory after a while of use. The names of the Wi-Fi networks and the list of seed words then came up empty, and some circles showed only their name.

- The ready pictures of the circles, which are kept so that pages come quickly, could take up to 1.5 MB of the outside memory, while a start leaves about 2 MB of it free. After a walk through many pages nothing was left for a long list or for a new circle.
- These pictures now give way so that 700 KB stays free for the page itself. A list that still finds no memory has all of them given back and tries again. A circle whose picture can't be made is drawn plain.

## v1.1.598 (2026-12-31)

- Create avatar has a new dance, Prance: springing from one foot to the other with the knees lifted high.

## v1.1.597 (2026-12-31)

Typing the words of a seed on the device: going back to a word that is already there.

- The area at the foot is the pad, as where a text of one's own is typed, with arrows up and down. A finger that moves on it brings it up over the keys, and the words that are there stand large, each with its number. The finger goes up and down through them, on the pad or on the words themselves. The X beside the word in the middle empties that place and it is typed anew; a tap on the pad brings the keys back.
- The rows over the keys show the place that is typed with its number, and the word before it. They turn under a finger: the word that comes to the middle stands there to keep, with a tap on it under the keys, or to change. After that it goes on with the next new word, and what was typed of that one is still there.
- "Next" is no longer on that area: a word is taken by its chip under the keys, or by itself when only one fits.
- Settings > Extras > Advanced > Pad list, to try both: on, the pad comes up with the large list; off, the keys stay and the pad turns the rows over them.

## v1.1.596 (2026-12-31)

- A text field that is full says so in plain words, as in "Full: 1,199 characters", in place of "1199 at most".

## v1.1.595 (2026-12-31)

- A wallet from a text of one's own no longer offers "Add passphrase" before it is kept: the text is the whole secret. Typed seed words still offer it, and Security still has the hidden wallet's passphrase. A wallet that was opened from a text with a passphrase added on that page is reached through Security now.
- An update that the device takes by itself while nobody uses it also keeps the time of the update.

## v1.1.594 (2026-12-31)

- The list of words that opens from the seed-word keyboard uses the long wheel of the Wi-Fi list: the same height, the same larger word in the middle, the same shading. Both pages now make it with one function.
- The columns of the letters beside it are much fainter: there, but hardly to be read.
- A finger that starts beside the column moves it as well, sideways and up and down. A sideways swipe no longer turns the wheel by one word when the finger lifts.
- On that page his eyes stand in the middle at the top and stay there; the letters stand under them. The line with the word's number is on the keyboard page only.
- Seed-word keyboard: after the X has taken a word away it stays, and each further tap takes the word before as well, until a key is pressed.
- Seed-word keyboard: as soon as the typed letters leave only one word, that word is entered and the next one begins. The X stands there to take it back with one tap.

## v1.1.593 (2026-12-31)

- After an update, the page that says what is new has two more lines: "Signed" with the date and time the version was signed, and "Updated" with the date and time the device changed over to it, both in the one date format and the device's time zone. With both lines there, the page lists two lines of news in place of three, so that it still fits without scrolling.
- The device now keeps the time of an update when it restarts into the new version. After the first update from a version that did not keep it, the time is the new version's first start.
- About: "Updated" stands under "Signed".

## v1.1.592 (2026-12-31)

- Screensaver: what a tap on the bulb did ("Screen stays on", "Screen will sleep") is now written near the bottom, in the place of "Swipe up to unlock", for two seconds. It used to stand under the bulb, where the avatar's hat could lie over it.
- Screensaver: the words "Swipe up to unlock" fade three seconds after a finger came. The swipe itself works as long as before.

## v1.1.591 (2026-12-31)

The page is named Avatar again, Screen is named Display and has Show tips, and two waits are shorter.

- **Settings > Avatar** has its name back, and its line "Shown on the screensaver", exactly as in 1.1.589: the rename of 1.1.590 is undone.
- **Display** is the new name of Settings > Screen, in the web app too.
- **Show tips** is a switch on Settings > Display, in the web app too; it is not about the avatar. The Avatar page keeps Show avatar.
- **Automatic update:** the countdown before a new version is put on is 20 seconds, not 30 (shared/settings.js upd_count). A swipe up still calls it off.
- **First steps:** while he says to swipe down from the top, the sheet with Settings only looks in at the top edge, 44 px, where it came 106 px down and lay over his words (shared/styles.js top.hang.edge).

## v1.1.590 (2026-12-31)

The clock is one time underneath, and Settings > Avatar is Settings > Screensaver.

- **Date & Time, the GMT wheel:** turning it moves the hour that shows at once, and the date with it across midnight, with Set Automatically on or off. Until now a time set by hand stayed where it was and only the zone's name changed.
- **Set Automatically:** switched on again, the time a server gave is back at once, also with no Wi-Fi at that moment, whatever a hand did to the wheels meanwhile; the next answer from the server sets it anew. The clock keeps how far a hand moved it (clock.c `hand`) and takes that back.
- **Screensaver** is the new name of Settings > Avatar, in the web app too: what is chosen there is what he has on in the screensaver. The line "Shown on the screensaver" of 1.1.588 is gone again, and the check boxes stand where they stood.

## v1.1.589 (2026-12-31)

About says what is used, dates are written one way, and the long answer to "Why is Jonemo safe?" is back.

- **About:** Memory, Storage and SD card each say how much is taken, as "846 KB of 7 MB used" and, on an empty card, "0 of 480 MB used". Until now each gave what was free. Memory is the working memory in use; Storage is what the chip's parts take, the two places for Jonemo and its settings.
- **Signed** stands on one row: "Signed 31 Dec 2026, 3:26 PM", in the time zone set on the device and with no zone named.
- **One way to write a day and a time,** on the device: 31 Dec 2026, and 31 Dec 2026, 3:26 PM, the hours as the 24-hour switch has them. About, the line "Checked" on Software update, the day a card copy was saved, the Date & Time page and the recorder's list (without the year) all take it from one place.
- **Date & Time:** the date stands a little lower, with more room between it and the two switches' names.
- **Why is Jonemo safe?** on the device has its six parts again, as they stood until 1.1.563, with "device" where they said "puck". The row opens them where it stands, and only the opened text scrolls. The four short lines of 1.1.564 said less, and "stays on the device" was not the whole truth for something that goes online.

## v1.1.588 (2026-12-31)

All of him is for his show, the Brightness page says what its bulb does, and lines of text get their gap from one place.

- **Avatar:** what is turned on in Settings > Avatar is what he has on in the screensaver, his show, from its first moment. The show no longer brings a face and clothes of its own one by one: it plays the same bits with what is his, his hands still come in, and at the end only what the show gave him bursts into marbles. On every other page, Home too, he is his two eyes. The Avatar page shows him as he is set and says "Shown on the screensaver". Waking up, he has what the page under him has.
- **Brightness:** the bulb at the foot is a sign with no circle under it, since it acts at once and opens no page. While it is on, Dim, Screen off and QR off all read Never and have no wheel; the times that were set are kept and are back when it goes off. The third row is "QR off", so all three say when something goes off.
- **After an update:** "from" stands clear under "Updated to", and the list under What's new has even rows.
- **Lines of text:** shared/styles.js has `lines`, the room from a line to the next (gap), from a block to the next (block) and between the rows of a list (list). The page after an update is the first that takes its places from it.
- A sign that is tapped and has no circle is one component now: the refresh sign of the Wi-Fi list and the bulb.
- **Home:** his eyes stand on the middle line from top to bottom. They used to take the largest free place among the circles, which could be to one side.
- **Date & Time:** Summer time moves the hour that shows at once, on and off, also where the time was set by hand. Until now a time set by hand stayed and only the name of the zone changed.
- **Wheels** turn a little to show that they turn only when their page opens, not again each time a switch on it draws the page anew (Set Automatically, the bulb).
- **About:** the date a version was signed stays whole on its row, with the time and the zone under it.

## v1.1.587 (2026-12-31)

Date & Time laid out anew, the seed switch turned round, and "device" where the texts said "puck".

- **Date & Time:** Set Automatically stands on top, its words before its switch. With it on, the time and the date only show; off, the hour and the minute are two wheels side by side that turn up and down, with AM or PM after them. GMT and its number are a wheel in the same row, always set by hand. The time's row is in the middle of the screen, 24-hour and Summer time under it, each switch under what it changes, and the date below them: underlined while it can be set, and a tap on it opens day, month and year, three such wheels side by side. The area "Set the date" at the foot is gone. Every wheel rolls on when let go, and the 24-hour switch redraws the hour at once.
- **Security: Save seed to device memory** takes the place of Forget on restart, turned round: off, a seed lives in working memory only and is gone at a restart or when the power goes. A stored setting keeps its meaning. The first setup asks it: "Keep your seed on the device after a restart?", Yes or No.
- **The setup's questions** have two circles that are never of one size or shade: the one a page is for is bigger and on the right. Use Wi-Fi?: Stay offline. Update automatically?: Yes. Keep your seed?: No.
- **"device", not "puck",** in every text on the device, in the web app and on the install page. The ten other languages have the new English lines and still their old wording.
- **The gap between the eyes and a page's name** is wider, one number for every page.
- **Screensaver:** a tap on the bulb says under it what it did: "Screen stays on" or "Screen will sleep".
- **After an update:** more air between "Updated to" and "from".

## v1.1.586 (2026-12-31)

Date & Time moves to General, and the first page of the puck teaches its two swipes in order.

- **Settings > General > Date & Time** takes the place of Settings > Extras > Clock, and it is the page the first setup shows too: a carousel for the hour and one for the minute, 24-hour beside the hour, GMT and its number, Summer time. The date has a page of its own behind "Set the date".
- **Set Automatically**, a new switch there: with it on the time comes over Wi-Fi whenever the puck looks for a new version, and stands on the page as one time with nothing to turn. Turning the hour or the minute in Settings switches it off. The time zone is always chosen by hand: nothing asks a server where the puck is.
- **First page of the puck:** the sheet at the top shows itself only while the tip says to swipe down, with the arrow, and no longer before. The first time Settings comes down it says "Swipe up to go back" with an arrow at the foot, its circles faint, as the web app does.
- **Names:** Settings > Face is Settings > Avatar, with the switch Show avatar. Security's switch reads Forget seed on restart.

## v1.1.585 (2026-12-31)

The reset's button moves, and the clock page is laid out anew.

- **Reset: the button to hold drifts about** until a finger is on it, as the circle on the first page of all does, so that nothing presses it by chance. A finger stops it and the seconds count; letting go early empties the ring and it drifts again.
- **Clock: every row in the middle.** The time zone reads GMT and its number, with no other words. A new switch, 24-hour, stands beside the hour at the first setup and beside Summer time on Settings > Clock; with it off the hours go to 12 with AM and PM, on the clock pages, on About, on Software update and in the recorder.
- **Use Wi-Fi?** says less: what Wi-Fi is for, a little air, and that offline, synced with an online device, the wallet stays cold. The home bar no longer lies under its two circles; the swipe up still leads back.

## v1.1.584 (2026-12-31)

The opening of the web app, in a new order.

- **One thing after the other.** The opening animation ends, then the bar under the circle moves down and up, and only then he says Swipe down for settings, with the arrow. The sheet with Settings shows itself each time he has said it.
- **Twice, then on.** He says it twice. With nobody pulling he goes on to his greeting and his hands; the tip returns at the next start, until Settings was pulled down once. The line about other pages that followed it is gone, in the web app and on the puck.
- **The way back is shown where it is first of use.** The first time Settings is pulled down in the web app, its circles are quiet, Swipe up to go back stands under its name, and an arrow moves up over the home bar, as in the puck's first steps.

## v1.1.583 (2026-12-31)

A fault in the puck's first steps, their order, and the first setup's clock.

- **Fixed: the first steps stopped at the pull from the top.** The page that asks for it had the pull switched off together with the way back, so nothing led on and the puck stayed there, after a restart too. The pull opens Settings there again.
- **The first steps in a new order.** After the circle comes the pull from the top, and the swipe up is shown only once Settings is open: These are your settings, Swipe up to go back. The page that taught the swipe up before there was anything to go back from is gone.
- **The first setup's clock page sets the time.** The hour and the minute are rows to turn, above the time zone and summer time, each the same carousel. Where there is no Wi-Fi, the page that follows asks only for the date.
- **No way back into the tests.** The clock page and the microphone page of the first setup have no home bar: the pages before them found out how the screen and the microphone are wired. From the Wi-Fi question on, each page leads one back as before.
- **Connect to Wi-Fi:** the sign that looks again stands at the right edge beside the middle name, where the glass is widest, and no longer beside the title.
- The tip about moving in the text shows only on the page of a large text, not where a password or a name is typed.

## v1.1.582 (2026-12-31)

A typing page made for large texts: Your text, and the text that is spoken.

- **The area at the foot is the pad, all the time.** A finger on it moves the place of the next letter in every direction, faster the faster it goes; four small arrows show it. A tap on it does nothing. The way back is still a swipe up from the home bar.
- **The page's word is a key.** Next, or Done, stands in the last row beside a shorter space bar, filled, and pale until there is something to go on with.
- Holding the space bar still brings the large pad up over the keys. Pages for a short entry, a password, a name, a seed word, are as they were: there the area is a button and nothing else.

## v1.1.581 (2026-12-31)

- **Web app: the bar under the circle is not there all the time.** It shows when the page has loaded, with its little move, and fades away 4 seconds after it was last used. A touch in the room under the circle brings it back for as long again; a touch where it lies does too, and a swipe from there moves the circle at once. A touch on the circle neither shows nor hides it: before, the bar went away for a moment with every one.
- **One rule for every page that looks for something new by itself.** A page that shows looks once a minute; a tab that doesn't show doesn't look at all and runs no timer for it, so a browser can put it to sleep; it looks at once when somebody comes back to it. Before, jonemo.com looked for its own new version every 5 seconds, and its timer went on in a hidden tab, though it asked for nothing there; the install page did the same, and read the count every 15 seconds while it showed. An install that is under way is never interrupted, as before.

## v1.1.580 (2026-12-31)

One address for installing and for the count: install.jonemo.com.

- **The puck reports an update to install.jonemo.com**, and so does the install page for an install over the cable; the page reads the count there too. The older address of the counter is used by nothing any more.
- **The counter has no page of its own any more** (counter version 13): the count stands on the install page. Opened at any other address it sends on to install.jonemo.com.
- The puck's line about putting a version on over the cable names install.jonemo.com.

## v1.1.579 (2026-12-31)

- **A wrong Wi-Fi password leads back to the password by itself**, as on a phone. The page that said so used to stay until it was swiped away, which the first set-up has not taught yet. Now the password page is back at once, what was typed is still there and swings from side to side, and "Wrong password" stands over it for a few seconds: a missing letter can just be added.
- **Web app: the bar under the circle goes nearly to the foot of the window**, 18 px from it, was 40, and the circle follows.

## v1.1.578 (2026-12-31)

- **The first set-up's Wi-Fi question has its own two answers:** "Use Wi-Fi" and "Stay offline". Since 1.1.568 the second one read "Cancel update", a word that belongs to the update page and had been borrowed here when it still said "Not now". "Cancel update" now shows on the update pages only.

## v1.1.577 (2026-12-31)

The pad over the keys works as on a phone: there while the space bar is held, gone when it is let go.

- **Hold the space bar, move, let go.** Held still for 0.45 s, the keys give way to the pad; the finger, still down, moves the place of the next letter in every direction, faster the faster it goes; lifted, the keys are back. 1.1.575 brought the pad up by a hold too, but left it up, with a curved line at its edge to close it by. That line is gone: the area at the foot never has anything on it but its word.
- **Install page: the numbers are read again every 15 seconds** while the page shows, was every minute. The page itself loads its new version when one is out, as jonemo.com does, never in the middle of an install.

## v1.1.576 (2026-12-31)

The install page gets an address of its own with the count on it, and the web app's bar is easier to take.

- **install.jonemo.com.** The install page and the count are one page there. The counter (install-counter/worker.js, version 12) answers at that address too: it passes the install page and its files on as jonemo.com has them, and gives its numbers as /counts.json, which the page shows under its lines: how many installs so far, and the last one with its version and time in the reader's own time zone. Every version, opened, also says when each was last installed. jonemo.com/install and the page at count.jonemo.com lead there as soon as the address answers, and stay as they are until then. Pucks go on reporting to count.jonemo.com, which keeps taking their reports as before; a report by cable counts from either address.
- **Web app: the bar under the circle can be taken from a little above it.** Its touch area began exactly at the bar's upper edge, so a finger that came down a few px over it took the circle's lower edge instead and nothing moved; it now begins 22 px above (shared/styles.js place.over_px). And the circle goes further down: until the bar is 40 px over the foot of the window, was 62 (place.foot_px), which on a phone is 55 px of way in place of 33.
- **Paper test: the circle beside the answers says "Skip the check"**, was "Skip", which read like one of the answers. And the test never asks for a word that reads like something to press, nor offers one as an answer: skip, continue, ok, cancel, ignore, next, back, done and others of that kind (shared/menu.js pin_copy acts), in a text and among the words of a seed alike. The lists that poems and stories are made of hold none of them.

## v1.1.575 (2026-12-31)

The area at the foot of a page is a button and nothing else, and the words of a seed always stand three to a row.

- **A button is only a button.** On every typing page the area at the foot carries its word (Next, Connect, OK, Done) and does that; it has no line on it any more and can't be pulled up. Until now the same area was the button and, pulled up by a line at its upper edge, the pad that moves the place of the next letter.
- **The pad comes by holding the space bar**, as on a phone: held still for 0.45 s (shared/styles.js typing.pad.hold_ms), the pad rises over the keys and works as before, a finger on it moves the place in every direction. Up there it is only a pad, with a curved line at its upper edge, like every arc that can be pulled: a tap on the line or a pull down brings the keys back. A short tap on the space bar is a space, a finger along it moves the place in its row, as before. The tip on a first typing page says "Hold space to move in the text".
- **Seed words: three columns, always.** Twelve words stand in four rows of three, numbered across, as twenty-four stand in eight; two columns could be read downwards. The letters are as large as the rows allow.

## v1.1.574 (2026-12-31)

Two wordings on the puck.

- **The paper test says "Fill in the blank:"** and under it the few words before the one that is asked for, in quotes, with a line where it goes. It asked "What comes after" before. The answers are the same circles (shared/menu.js copy.asks_text).
- **My coins: the drawer's words stand in the middle of it**, halfway between the top of the glass and the drawer's lower edge, as in the web app. They stood right over its bar, at its lower edge (main/quick.c).

## v1.1.573 (2026-12-31)

One page for speech, a screen test that can't be passed by luck, and the web app's first seconds in the right order.

- **Speech, one page.** Settings > Extras > Advanced has one circle, Speech, in place of three. Its page shows what the last speaking took and what the last Speed check measured, in small letters under its name, with two circles: Speak and Speed check. Done on the keyboard comes back to this page, with the new numbers on it, and so does a finished check. The check's page shows at once and says which of its three steps it is at; until now the measuring started before the page had been drawn.
- **Screen test.** It asks "Can you read this?": the test is whether the screen shows anything right, not how sharp it is. The circle is bigger, moves about two and a half times as fast and further to the sides, so a finger put down blind misses it; held, it still stands still. The ring at the rim that counts down is 9 px thick, was 16 (shared/styles.js screen_test).
- **Software update says when it last looked**: "You have 1.1.573, the latest" and under it "Last checked" with the day and the time, by the puck's clock. Kept over a restart (settings look_at, look_for), and shown as long as it was this version that was found to be the newest.
- **Circles under rows of switches differ in size.** No two the same: the biggest 56 px, each next one a seventh smaller, and which circle is the biggest goes by the page (map.alike_most, map.alike_step). Software update, Security.
- **Web app, first load: the tip first, then the sheet.** Where he says "Swipe down for settings", he says it before the sheet with Settings shows its edge by itself; until now the sheet came first.
- **Web app: the bar under the circle moves once.** After the circle has landed, the bar goes down and up twice by a few px, and the circle with it by less than half of that: so one sees that the bar moves the circle (shared/styles.js place.nudge). A touch on the bar ends it.

## v1.1.572 (2026-12-31)

A new wallet gets a name of two words, the install page asks before it talks to a device, and two circles are no longer oversized.

- **Wallet names.** A new wallet is named with a word for how something is and a word for a thing, each taken at random, as in Fluffy accordion: 63 first words in shared/names.js (SHARED_NAME_KINDS) beside the 212 things. Never the same pair twice on one puck or card, nothing of it comes from the seed, and none of the words is a seed word. On the puck and in the web app.
- **The install page talks to a device by itself only when asked.** A switch under the list, Check connected device, off whenever the page opens. Off, the page leaves a plugged-in device alone, also when a new version is out; turned off, it lets go of the port. Install, pressed, works as before. Until now an open page updated a puck it knew by itself.
- **The install page's list is headed Select device**, since not every device is a puck. The line that began with Newest is gone: each device in the list has its version on a line, and under it when it was signed, in the reader's own time zone. Every version, opened, shows that time as well.
- **Software update, on the puck**: Check now and From a file are as big as circles elsewhere. Circles under rows of switches were sized to fill the glass together, which made two of them very big; none is now bigger than 48 px across the radius (shared/styles.js map.alike_most). Security is the same.
- **Turning lists**: the ones beside the middle fade out before the edge of their window, so none looks cut off (carousel.deep).

## v1.1.571 (2026-12-31)

Lists that are bigger in the middle and nudge, words numbered across, more air under the eyes, and the count page in the reader's own time.

- **Turning lists.** The one in front is the biggest, the ones beside it get smaller and paler, and nothing else marks it: no band behind the Wi-Fi names, no lines, no arrows. Once, a moment after its page has come, a list leans a little to the side and back, so that one sees that it turns; a finger on it calls that off. Where many stand close together (the five rows of the clock by hand) they fade as before. On the puck and in the web app, from shared/styles.js carousel (shade, deep, nudge).
- **The words of a mnemonic are numbered across**: 1 2 3 in the first row, then the next row; twelve words stand in two columns, more in three.
- **It's written** is the word on the area under a story, in place of Written down.
- **The paper test quotes a few words**, in quotation marks, and asks what comes after them: up to three that stand before the answer in its row. The last of them stands nowhere else in the text, so the run doesn't either.
- **The PIN's numbers only fall.** Settings > Security > Number grid is gone. Rows are left for one case alone: when the pile can't be worked out sixteen times in a row, so that a PIN can still be typed.
- **More air under his eyes** on every page of the puck, 6 px, and the same in the web app (page_name). The clock set by hand has its five rows lower, clear of the page's name; since 1.1.564 the name stood in the first row.
- **Language, in the web app**: the pick is made on the area at the bottom, and its word is in the language that stands in front on the wheel.
- **count.jonemo.com** shows every time in the reader's own time zone, the last install with its time too (counter version 11). It has been reloading itself every 15 seconds while it is in view, and still does.
- **jonemo.com/?bar=1** writes in the window's corner what the bar under the circle measures and what each touch on it reports, for a phone whose browser can't be looked into from outside.

## v1.1.570 (2026-12-31)

The screen test on the puck is one page with a circle to hold.

- **One page, said once.** "Screen test", "Is this sharp?", and under it when the other setting comes and that a blurry one only has to be waited out. The second page that asked whether to keep the screen is gone, and so is "1 of 2".
- **A circle that drifts, to hold for 3 seconds.** It moves slowly from side to side, so a tap out of fright on a blurred screen meets nothing and settles nothing. A finger on it stops it, its ring fills, the other setting waits, and the page says to keep holding and then to let go; let go before, and the ring empties. What comes next starts when the finger has lifted.
- **Eyes at the top, the page's name under them**, as on the other pages.

The values are in shared/styles.js (screen_test).

## v1.1.569 (2026-12-31)

Updates over Wi-Fi come piece by piece on lines of their own, the coins page gets a drawer, and the way back always shows.

**Updates: what was seen, and what this is.** A puck that had run for a while took a new version at a crawl or not at all, and the same puck right after a restart took it at several hundred KB a second, three times in a row. The cause is not proven. This version changes the things that could be it, and shows numbers when it happens again:

- **Each half megabyte on a line of its own.** The file was fetched on one line that stayed open and unread for the seconds in which a piece was written to the flash; the other side then waited and went on only when it asked again. Now each piece is asked for as just its bytes, the line is closed when they are here, the piece is written, and the next one comes on a new line.
- **Memory first.** The pictures kept ready for the next page are given back before a download starts.
- **A look for a new version every five minutes** in place of every minute: each look starts the radio and stops it again.
- **A download that crawls shows the numbers** a failed one shows (under 20 KB a second), in place of the hint, as long as it crawls.
- **The speed** is the average of the last seconds and changes every third second.

**Settings > Wi-Fi right after a restart** said "One moment" and then to try again in a few seconds: the puck itself was on the Wi-Fi just then, looking for a new version. The page now waits for the line to be free and opens by itself; only after 20 seconds does it say to try again.

**My coins: a drawer in place of the hole at the top.** Nothing stands at the top any more. When the page opens, a drawer shows itself for a moment, "Drag here to remove", and goes. A coin that is held brings it out again, "Drop to remove". Pulled down from the top it is the page with the other coins, where a tap adds one; with no coin yet the page says "Pull down from the top to add coins". Settings is one page back from there. The same in the web app, whose page is now also titled My coins.

**The way back always shows.** Where a swipe up goes back, the bar at the bottom is there for as long as the page is, and the circles rest on it from the start; it comes and goes only with the page. Before, it sank after three seconds, the circles sank with it, and a swipe up from there could catch a circle in place of going back.

**Reset** counts down from 10 in place of 20.

## v1.1.568 (2026-12-31)

Updates over Wi-Fi: more tries, a code that says why one failed, and plainer words.

**What was seen**: on one puck a download stood still and ended with "The connection dropped too often", and one that had come whole ended with "Jonemo could not change over". After a reset the same puck on the same Wi-Fi took the next version at about 490 KB a second. GitHub gives the file out at full speed, also from its middle. Why the puck stalled is not known yet, so this version finds out and is harder to stop.

- **A code under the reason** when an update fails, six numbers with dots: the Wi-Fi's strength (dBm, without the minus), the least of the chip's own memory that was ever free and its largest free piece now (KB), the piece of outside memory the file went through (KB), how often the line was opened, and what stopped it last with its number (1: the line didn't open, 2: GitHub answered something else, 3: nothing more came, 9: no memory for the task that changes over); after them what the change over answered (main/newer.c).
- **The change over** is tried three times, and where there is no memory for a task of its own it is done at once by the page itself.
- **The download** gives up on a silent line after 10 seconds, not 15, joins the Wi-Fi anew after every third try in a row that brought nothing, and has 12 such tries, not 8. A look for a new version tries three times before it says that GitHub did not answer.
- **The speed** is in bytes a second under 1 KB, 0 too. Until now the page never showed less than 1 KB a second, also when nothing came at all.
- **More of the chip's own memory is free**: the picture behind every page and the digits of the spinning ring lie in the outside memory now, 17 KB together. The Wi-Fi and the tasks of an update take theirs from the chip's own, of which about 50 KB are free on a puck at rest.
- **Words**: "Updating in" and "Update", never "Installing in" or "Install"; "Update automatically?". On "Cancel the update?" the answer that cancels is "Cancel update", not "Not now", and the page has no way back: one of its three answers.
- **A page that only says something**, like "Not this time": its bar at the bottom stays, and a tap anywhere goes back too.
- **Wi-Fi**: "Your Wi-Fi" no longer has the line about new versions and amounts under the network's name. "Use Wi-Fi?" says: "It brings new versions and lets the puck pay by itself. Or keep the puck offline, beside an online device."

## v1.1.567 (2026-12-31)

Long names take less room, two names changed, and the web app's bar keeps clear of the phone browser's own strip.

- A name of 25 letters or more may stand in four lines, not three at most, so that its circle is no wider than its longest word asks for: rows.name_four in shared/styles.js, breaks() in js/circle-map.js and words_breaks() in main/ui.c. Shorter names are laid out as before.
- "Watch key" on the wallet's page is "Show my watch key to another device". "Coins" is "My coins", and the page it opens has the same name.
- Web app: the bar under the circle stops 62 px above the foot of the page (place.foot_px), where a phone's browser keeps the edge for its own toolbar and takes the first touch for itself. Its touch area no longer hands the start of a touch to the browser. Where the circle stands is not kept any more: every load starts in the middle.
- jonemo.com/install: the sentences about the list of boards are in all ten languages.

## v1.1.566 (2026-12-31)

The install page takes two more boards, and spoken words should come sooner.

**jonemo.com/install**

- Under the round screen there is a list of boards. "Big or small puck" is as before: the page tells them apart by their chip. New in the list are VIEWE's 1.5 inch knob (UEDX46460015-MD50ET) and Waveshare's ESP32-S3-Touch-LCD-1.85B, each with its own file, version 1.1.560, signed like a puck's. These first versions have no Wi-Fi in them, so they never update by themselves.
- A chosen board is always asked about once, with its picture and name, before anything is written: its chip is the same as the big puck's, and nothing on a board says which one it is. A board that runs Jonemo laid out as another board's is never updated by itself: the page asks which board it is.
- The page can't save what is on a board before it writes. It says so when one of the new boards is chosen.
- For a chosen board the browser's list shows every port, since such a board may speak through a chip of another maker.

**Speech**, on the puck

- What limits the reading of speech is not the sums but the line to the outside memory and the flash: with both cores at work it was only a fifth quicker than with one. So less goes through that line now. Each head of the attention goes over all new frames before the next one, the taps beside each other in time take sixteen places of every frame at once, and the second convolution has its weights pass once for a row, not twice. On a computer set to the chip's cache, a sixth less is fetched for the same clip, and every word is the same as before.
- The chip fetches 64 bytes at a time from the outside memory and the flash, not 32 (sdkconfig.defaults).

## v1.1.565 (2026-12-31)

Names for wallets, the language page back, and a few faults of 1.1.564.

- The web app's language page was blank in 1.1.564: the size of its wheel had gone with the page for changing a word. It has its own place in shared/styles.js now, carousel.language.
- A new wallet gets a word as its name, such as Lantern or Compass, in place of Wallet 1. The words are in shared/names.js, for the web app and the puck. Each is a plain thing, taken at random, never twice on one device or one card, and it has nothing to do with the seed. None is a word of BIP39, and tools/names_data.mjs stops at one that is. Wallets that are there already keep their names. On the puck the one that is open can be renamed too, by a tap on it in Wallets. A wallet from a card keeps the name of its copy.
- "Go on without a copy" speaks of the coins as long as the wallet has no name yet.
- The first page of the setup is a screen test: "Is this sharp?", what to do if it is blurry, and the seconds until the other setting comes. Its circle says "It's sharp".
- When Settings is pulled down, his eyes stay on the page below and are covered with it. The sheet has him at its own top once it is nearly down, so he no longer crosses its circles.
- The bar under the round screen in the web app works from the start, also while the opening runs and while Settings shows itself after it. Until now the first swipe there only ended those.
- With the PIN's keys in rows, the dots now have room over them. In 1.1.564 they still touched the first row, though its entry said otherwise.
- The check of the paper asks what comes after a name or a thing, with that word in quotation marks. Only in a text with too few of those does it take other words.

## v1.1.564 (2026-12-31)

A wheel that really spins, every page laid out the same way, and the arc at the foot of the glass tried as a button.

**One layout**, in the web app and on the puck

- On every page his eyes stand at the top and the page's name right under them. Until now the name of a page of circles went wherever the circles left it the most room, and pages with switches had it at the very top. Only the first screen, the clock and the screensaver have him in the middle. One place in shared/styles.js, page_name, says where.
- Settings, pulled down from the top, has the same solid edge as the bar at the foot of the glass: light above, its own shade below.

**The arc as a button, on trial**

- "Written down" under a poem or a story, "Next" on the page with the seed's number, OK once the PIN is on, and every other page that already had that arc: it is low where it is only a button, and tall, with a line to pull it by, only where a finger can pull it up over the keys. All other single buttons keep their circle for now.

**Poems and stories**

- One way to change a word: a tap marks it, another tap puts a random one there, a swipe on it rolls through all that fit. The second page for that, which came up when a finger rested on the word for half a second, is gone, and so is the web app's page for typing a word.
- What to do stands beside Another in two rows and changes with the marked word.
- A text longer than its area goes softly into the page at the edge past which there is more. The round arrow and the hard edge over the buttons are gone (main/ui.c soft_edges).
- After "Written down", and after the words of a mnemonic, three short questions check the paper: "Which word comes after Helen?", "Which is word 7?", with three words to pick from. In a text only a word that stands there once is asked about. A wrong answer leads back to the text and to new questions. It can be skipped by holding. No question and no answer is kept.

**Spin a seed**, on the puck

- 64 numbers. A real swipe throws the wheel for 6 to 14 whole turns; it flies by as a blur and slows down like something heavy. A slow drag goes back and doesn't count. Every number is equally likely, and tests/host/spin.c shows it.
- 22 spins make 12 words, 43 make 24. How the seed comes out of the spins and the chip's own noise has not changed, and seeds made before open as they did.

**The PIN**, on the puck

- "Confirm your PIN" and "Enter the same PIN again". With the numbers in rows, nothing lies on the title or the dots any more. "Forgot your PIN?" is small and at the top.
- Nothing is said before the screen goes dark or locks. A small lock stands at the top only once it is locked, on the screensaver, the clock and the PIN's page, and it opens with the right PIN.
- The page about the copy speaks of the seed and says "On paper". For a seed made from a text the copy is that text, and the 12 words don't come up there. If the paper was checked just before, "On paper" is done at once.

**The first setup**, on the puck

- A swipe up goes one page back and never out of it.

**Also**

- All words of a mnemonic stand on one page, 24 in three columns. "Why is Jonemo safe?" fits on the glass.
- Any text: "Generate a poem or story" and "Enter my own". The first screen says "Sign a transaction from another device".
- On a page whose code fills the glass his eyes no longer go from side to side.

## v1.1.563 (2026-12-31)

Poems are back beside the stories, every page of text fits on the glass, and he looks calm where nothing is wrong.

**Poems and stories**, in the web app and on the puck

- **Another gives a poem, then a story, then a poem.** One circle makes either; which one comes first is left to chance. The page's name says which it is: Poem or Story.
- The poems are made as they were before the stories took their place, from the same words, without any that is on the BIP39 list. All of them stand in one file, shared/poem.js, for the web app (js/poem.js) and the puck (core/poem.c).
- Marking a word, a tap for another one, rolling through what fits and scrolling work the same on both. In a poem a word that rhymes only changes to one that rhymes as well.
- Two samples: "In July the beaver cherishes beaming hot statues / And its teacher adopts cuddly white tutus / It reaches mysterious woven bassoons / And as its tutor reads about swampy balloons", and "A rhyme for Ted / Who sees a purple thread / He cheers hearty quills / Till he pats festive dills / He trails airy wobbly blocks / While he strums balmy pink woks".

**Reset**

- Each page asks a short question, "Erase the puck's memory and the SD card?", and says under it in smaller letters what is lost. None of them has to be scrolled.

**No page of text scrolls**, on the puck

- What stands under a title gets smaller letters where it is too long, then the title, and never smaller than reads well (main/ui.c page_fits). A poem, a story, a text of your own, the list of words for the paper and the long text in About still scroll, and wheels to pick from stay as they are.

**His face**

- On Reset, while it is held and counted down, and on every page that only asks something, he looks calm: neither a smile nor a frown. The corners of his mouth go down only when something failed. By himself he no longer frowns.

**The first setup of the puck**

- **Is this sharp?** The page that tries the two settings of the screen says that it may turn blurry, in how many seconds, and that it comes back. A thick ring round the edge empties meanwhile, so that it can be seen on the blurred one too. After a tap it asks once more, "Keep this screen?", and goes on switching if nobody answers.
- **Only one line at a time in the first steps.** The line at the bottom leaves with its page, and the one at the top slides in after that.

**A new PIN**, on the puck

- From six digits on, the line says that OK is enough and that more can be added.

## v1.1.562 (2026-12-31)

One SD card holds the copies of several wallets, each locked or not, as you choose, and the web app's circle throws a soft shadow on the floor.

**The web app's circle**

- **Its shadow falls on the floor below it,** wide and faint while it is high, small and dark once it lies there. The floor is only shade now: no line shows where it meets the wall.
- **The line below, which moves it, no longer touches it.** It lies a little in front, past the shadow (js/circle-room.js, js/circle-place.js).

**Backup**, on the puck: Settings > Security > Backup, with a wallet open

- **A card holds several wallets.** "On this card" lists them, each with its name and whether it is locked. A copy is never written over: each is a file of its own (core/cardcopy.c, main/card_ui.inc).
- **Lock this copy?** With a password, which is what he suggests; with a PIN; or not locked. Each has a page that says what speaks for it and against it, before anything is written.
- **A tap on a copy** opens it, which also shows whether it is still good, or erases it from the card. The puck and the paper stay as they are.
- A copy that an earlier version wrote is listed as "Older copy" and opens as before.

**Load from SD**, on the puck: I have a wallet

- It shows the same list, and opens the one you tap, with its password or PIN.

## v1.1.561 (2026-12-31)

The line at the bottom and at the top is a solid thing that slides in and out, a story scrolls without a word changing, a private key is copied and shared from its own page, and the web app's circle stands in a room.

**The line at the bottom and at the top**, in the web app and on the puck

- **It lies there like something you could pick up:** light on its upper edge, its own shade below, a shadow on the page. It is one part, drawn from the same numbers in both (shared/styles.js home_bar solid; homeBar in js/circle.js, home_bar_rows in main/ui.c).
- **It slides out past the rim and back in, and never fades.** What lies on it rides down with it; as it comes back it lifts what lies there. A circle that was already lying where it comes in is pushed up, not covered.

**Your story**, in the web app and on the puck

- **A swipe always scrolls.** A tap marks a word with a plate round it, and only the marked word changes: tap it again for another, or roll it up or down. Until now a swipe that began on a word changed it.
- **Nothing stands under the story** that could be read as a part of it.
- **What it can and can't do is said once,** with its words: the text makes the 12 words, and they can't bring the text back.
- On the puck, a word that turns in a long story leaves the other rows where they were.

**Private key**, in the web app

- **Copy and Share work again, and are held on the page of the key itself.** They needed a page of their own, and a phone that doesn't take a copy from so long a press did nothing. The ring now fills round the sign, what it means stands there meanwhile, and such a phone says "Now tap it to copy".

**Coins**, in the web app

- With a watch key too, a coin thrown to the top is removed, and Other coins brings it back.

**First steps**, in the web app and on the puck

- After "Swipe down for settings", he also says that a swipe up from below goes back.

**The web app's circle**

- **It stands in a room:** a floor, a wall, light from above, and a shadow that gets darker and smaller as the circle comes down on it (js/circle-room.js).
- **It rests on the bar under it.** It used to end up a little above it.

**The cap** has its logo where it was before 1.1.532.

## v1.1.560 (2026-12-30)

His pointing hands move like real ones, everywhere he points at a circle.

**Pointing hands**, in the web app and on the puck

- **They come from him.** Until now a hand came in from outside. Now each starts beside his face, reaches out to the circle, taps it and goes back the same way (js/circle-guide.js, main/guide_lv.c).
- **The right hand for what is on the left as you see him, the left hand for what is on the right.** One goes home before the other comes, and a wrist bends no further than a real one. Only where a circle leaves no room on its own side does the other hand come.

## v1.1.559 (2026-12-30)

Spoken words come sooner on the puck: far less of the speech model is read from the slow flash.

**Spoken words**, on the puck

- **More of the model lies in the quicker memory while somebody speaks.** The puck's own times showed that only 0.7 MB of it did: what is free lies in several pieces, and only the largest was used. Now all of them are (main/hear.c), and the 0.9 MB in which the sounds of a phone are put together, since nobody listens for those then.
- **Less goes to and fro.** What leaves the widest matrices is bent and measured where it is made, not fetched twice more, and what meets them is fetched half as often (components/ears). The same words as before, letter for letter.
- **Speed check** also says over how many wires the flash is read.

## v1.1.558 (2026-12-30)

The line at the bottom is something the circles lie on, the clock has a time zone and a switch for summer time, the first steps say how to go on, updates that broke off come again soon, and a speed check shows how quick speech is read.

**Circles and the line at the bottom**, in the web app and on the puck

- **The line is a thing the circles can't go through.** They bump against it, come to rest on it and roll off its ends. When it fades, those that lay on it fall to the foot of the glass; when it comes back, it lifts them gently (js/circle-map.js floor, main/circles.c circles_floor). On the first screen, which has no line, they fall all the way.
- **A touch that begins on a circle belongs to that circle.** Only a swipe from the line, or from the free edge below the circles, goes back. The line's own place always does, also while a circle lies there; a tap there is the circle's.

**Clock**, on the puck

- Time zone as GMT plus or minus, and **Summer time** as a switch. One zone for the whole puck: About gives the time a version was signed in it, and names it.
- By hand, for a puck without Wi-Fi, on a page of its own.

**First steps and texts**

- "Circles open a new screen" in place of the text that said circles are actions.
- Over Settings the first steps now say what this is and how to go on, with an arrow at the line.
- Reset says in its titles what is erased, and in its texts what will be.
- The page Addresses is called **Coins**, in every language.

**Updates**

- Six hours of quiet come only after somebody put a new version off. One that broke off is tried again soon, and a version newer than the one put off is offered at once. Software update says in one line why none comes by itself.

**Speech**, on the puck

- **Speed check** in Settings > Extras > Advanced reads the same made-up sound every time, with one core, with both, and with both while the page draws, and says how long each took.
- The times on Speech speed stay over a restart, and over one where it broke off.
- 1.1.557 could stop in the middle of the reading and start again. The reason isn't known yet. About now also says what the chip itself gave as the reason, and if it happens while both cores read, only one reads from then on in that version.

## v1.1.557 (2026-12-30)

Spoken words come sooner again, a page says how long the reading takes, there is always memory for looking at a PIN, and About says in UTC when a version was signed.

**Spoken words**, on the puck

- **The model is read once in each look, not up to six times.** Its weights lie in the flash, which is slow. When two cores shared the work, each of the four parts of a step fetched the same weights again. Now a matrix is shared by its rows, so all of it is fetched once for all of the sound (components/ears).
- **The language model is asked much less often.** What it said about the same words is kept, it is asked only where it can matter, and not at all about the last half second, which is read again anyway. When nothing more comes, that is made up for before the words stay.
- **What is read most often is copied to the outside memory** first, as much as is free, since that is read several times as fast as the flash.
- The second core finishes the small part it has begun before the screen gets it back, so the first never waits for the screen.
- Counted on a computer, for the same twelve texts: 6.2 MB from the flash for each look, 42.9 before. 30 of 534 words wrong, 28 before.
- **Settings > Extras > Advanced > Speech speed** has the times of the last speech, as measured on the puck.

**PIN**

- "Restart first" could come after somebody had spoken: looking at a PIN needs 2 MB in one piece, and the memory was there, but no longer in one piece. Now that piece is put aside when the power comes on. The speech works in it and gives it back.

**Time**

- **About** gives the time a version was signed in UTC, and says so, however the clock is set.
- In the first setup, Next without touching the clock took the hour that stood there for one set by hand. Once the Wi-Fi knew the right one, a wrong time zone came of it, and every clock was off by that. Now only what was turned counts.

## v1.1.556 (2026-12-30)

Spoken words come sooner, the circle under the keys can be pulled up to swipe through a text, a long text can be moved with a finger, Brightness is one page, every button lies at the very bottom, and Jonemo's eyes are on every page.

**Spoken words come sooner**, on the puck

- **Only what is new is worked out.** Until now everything since the last pause was read again from its start before new words could show, so the longer a sentence, the later they came. Now a frame of 80 ms is worked out until six more have come behind it, and then it stays (components/ears).
- **Both cores share the work**: in each step whoever is free takes the next few frames.
- **Speech without a pause slides on** in place of being cut and read once more, and a last word that was already read is not read again at a pause.
- With twelve texts spoken by computer voices as many words are right as before, 507 of 534. In a simulation of one core at half the speed of speech the longest wait went from 7.6 to 2.8 seconds.

**Swiping through a text**, on the puck, wherever something is typed

- **The circle under the keys can be pulled up** by the line at its top. The keys make place for five larger rows of the text.
- **A finger on it moves the caret in every direction**: a row up or down, a letter to either side, faster with a quick finger, and the text goes along. A tap on the text itself still puts the caret there.
- **Slid down again, or with a tap on its line, the keys are back**, with the caret where it was left. While it is up, a swipe up is the text's and leads nowhere; from the home bar it is Back again as soon as the keys are there.
- A page with nothing typed yet, or for one word of a mnemonic, has no line there.

**Long texts**, on the puck

- **Up and down with a finger** moves the text, both while it is spoken and over the keyboard. A flick makes it glide, it comes to rest on a whole row, and a thin line beside it shows where in the text you are (T_ROLL in main/keyboard.c).
- **While you speak** the text stays where you moved it, also as more words come. Back at its end it follows again.
- **Over the keyboard** a tap puts the caret on the letter under the finger, and so does a slide sideways. The next letter you type brings the caret back into sight.

**Buttons**

- Single round buttons rested on an unseen edge above the home bar. The bar fades after three seconds, and then they hung in the air. Now every circle falls to the foot of the glass, and the bar is drawn over it, in the one of the page's two colors that stands out there.
- A tap where the bar crosses a button is the button's, and a swipe up from there still leads back: on the puck also from a coin or a person that lies there, in the web app also on pages that are no menu.

**Settings > Screen > Brightness** is one page now: the slider, the times for Dim, Screen off and QR on, and the bulb that keeps the light on. Backlight is gone.

**His eyes**

- They look for the best place anywhere on the page where the middle has no room, smaller if need be, and keep clear of words and pictures a page draws itself (hv_find in main/ui.c, js/circle-hover.js). So they are there on Colors, on every page with a keyboard, the PIN's numbers, an address and its other side, Wi-Fi, the swap tray and the simulator too.
- They stay away only from pages where he already is or that are one moving picture: the opening, the line stories, the game and the globe of colors.

**PIN**

- Each number has a shade of its own, the same every time, between the page's two colors: 1 is the darkest, then 2, and so on to 0, the lightest.
- With the numbers in rows, how many digits there are stands in the title's place, no longer under the first row.

**Languages**: the texts that came with 1.1.554 and 1.1.555 are written in all ten.

## v1.1.555 (2026-12-30)

Text can be spoken in place of typed, one pull from the top opens all of Settings, every button rests at the bottom, and downloads no longer stand in their own way.

**Speak in place of typing**, on the puck

- **A microphone stands beside the text** wherever something is typed. Tap it and speak: the words appear while you speak, paler as long as they may still change. Done brings the keys back, and a wrong word is tapped and corrected there.
- **It all happens on the puck.** Nothing you say is sent or kept, only the words you go on with. For the words of a mnemonic only its 2,048 words are listened for, and all of them are shown to compare before anything opens.
- **Its files, 9 MB, come over Wi-Fi once**, by themselves while the puck rests, or at the first tap with a ring round the screen. Each part is checked against the SHA-256 in the signed program. Later versions leave them where they are: they lie at the ends of the two rooms for versions and behind the settings, and the partition table is the same (main/speech_place.h).
- **The recognizer** is our own code for a free model (esp32/components/ears). The separate speech test program is gone; Speech test in Extras, Advanced is the same keyboard.
- **One file for the USB cable** can bring Jonemo with all of it, with nothing left to fetch. It ends before the settings and a kept seed; the first start puts the last part in its place (tools/speech_pack.py).

**Downloads**

- While a piece of flash is cleared or written the chip does nothing else, and what arrives over Wi-Fi just then is lost. A new version was cleared 4 KB at a time between two packets, some 800 gaps, and the line slowed down with each. Now half a megabyte comes at full speed into the outside memory, the line falls quiet for an eighth of a second, and only then is it cleared, 64 KB at a time, and written (pour in main/newer.c).
- More may be under way at once, 56 KB in place of 32.
- **Last download**, in Extras, Advanced, says how long fetching, clearing and writing took.

**Settings and buttons**

- **One pull from the top** opens all of Settings, and a swipe up closes it. The page of lights halfway down is gone. Brightness and the bulb have a page under Screen, and Wi-Fi has its place in Settings.
- **Every round button falls to the bottom** of its page, by one rule for all of them (rest_at in main/ui.c, restAt in js/circle-map.js). Where a list or a text fills the page, Next is the arc at its foot. A check now walks every page for buttons that float, buttons that lie on words and text that comes into the shaded edge.
- **The first steps** go on by what each one teaches: a tap on the circle, the swipe up, the pull from the top. There is no Next beside a swipe any more, and the swipe up no longer leads back to the page before.
- **Require PIN, New PIN, Your Wi-Fi, the story and a recording**: words that ran under a button, over the edge or into each other have their room.

**His eyes, coins, keyboard**

- **His eyes are one thing now.** From page to page they glide to where they are next, in one move, on the puck and in the web app, and never vanish and come back somewhere else.
- **Coins** that are thrown bounce off each other in the air too, small ones off big ones.
- **The band behind the picked network** is lighter on a bright page and darker on a dark one. 123 has more room. The watch key's page has one pair of colors. In the simulator the dots under a value are touched or swiped to get to the next one.

## v1.1.554 (2026-12-30)

About says when its version was signed, Timing is now Backlight, the bulb counts down to what comes next, and the screensaver starts ten seconds before the light goes down.

- **About**: under the version stands when it was signed, on the puck in its own time zone and also without Wi-Fi once it is known; the web app says when it was released. The puck also says how much room is left on an SD card, whether there is one, and follows it as it goes in or out. "Phrase or seed?" is gone, and "Why it is safe" is one row, Why is Jonemo safe?, that opens its text right there and closes it again (main/about.inc, js/circle-about.js).
- **Backlight** in place of Timing: Dim 20, 30, 60, 90 or 120 seconds, Screen off 30 to 120, QR on 30 to 120. Never stands last, after the longest; a code on the screen always has its time. A saved time that is no longer there becomes the next longer one. His tip before the page is gone.
- **The bulb** says what comes next and counts it down: Dimming in 10 seconds, then Screen off in 30 seconds. It comes as the screensaver starts and again as the light goes down. Putting it out starts those ten seconds again.
- **The screensaver** starts 10 seconds before the light goes down, still at full light; with Dim at Never, 10 seconds before the screen goes off. The PIN's waiting time counts from the same moment as before. The web app never dims, and its own time stays as it was.
- **Signing a version** also signs the time of it, as a second text, so the versions out there check the first one as they always did (core/release.c, tools/sign-release.mjs).

## v1.1.553 (2026-12-30)

Connect to Wi-Fi, the keyboard and the PIN page are drawn anew, new versions can install by themselves with one tap, and every hold says how it goes.

- **Connect to Wi-Fi**: the networks turn on a wheel, the one in the middle larger on a soft band, with looking again as a round sign at the bottom. The one picked goes straight to its password.
- **The keyboard is only letters now**, bigger and further apart, with nothing drawn round them; the space bar is only its word between two arrows, and 123 stands left of z. The page is the two base blues only, with shift and delete mirrored at the two ends of the space bar. Connect stays faded until there are enough letters. The touched letter stands over the finger on a tile and is gone 0.2 seconds after it lifts. In a password the last letter can be read for 1.5 seconds, then it is a dot, and an eye shows them all. An X in a circle beside any text clears it. A full field says how many fit. While a mnemonic phrase is typed, one or two words that fit stand beside each other; with more, their number leads to all of them.
- **The PIN page** says how many digits are there and how many it takes, 4 of at least 6, with its dots on one line. OK is green and the one that takes a digit back red; a new PIN has 32 digits at most.
- **Connected**: once Wi-Fi is there for the first time, one question: Install new versions automatically? Yes switches both on, looking for them and installing them, and looks at once.
- **Auto update on the page of a new version** switches the same setting, where that is the only reason it asks. Not now and calling it off never change it.
- **The first steps** stand in place of the page of the two swipes, and none goes on by itself: circles are actions, a swipe up from the bottom goes back, a pull from the top opens the light and settings. The last one goes on once the lights were pulled down and put away.
- **A finger that slides off a circle** and lifts beside it no longer counts as a tap on it.
- **One round button** for all of these pages, with the shading of every other and no ring (low_circle in main/ui.c). The bulb and its words have a ground of their own over a page.
- **The web app's passphrase** is dots until its eye is tapped.

A finger that holds a button covers what stands on it, so every hold says in the upper half how it goes, and it starts when the finger lifts.

- **Keep holding**, with the seconds that are left in big digits, takes the place of the page's text while a button is held: Reset, a wallet's Delete and Skip for now on the puck, Reset and Copy or Share of a private key in the web app. Once it was held long enough it clicks and says **Let go now**.
- **What the hold is for starts with the lift**, not under the finger, so that lifting it can't press what comes next, like Press to cancel reset. A finger that slides off the button calls the hold off, at the end of it too.
- **Hold to sign** says it in its bar at the top, with the payment still in sight, and signs when the finger lifts.
- **Holding delete on a PIN** goes on taking digits back, with the keyboard's timing.
- **The line at the bottom edge** stays and lights up while the swipe up is explained by the guide or the first steps. It had faded there after three seconds, beside its own arrow.
- One part does all of this on the puck (hold_t in main/ui.c) and one in the web app (js/circle-hold.js), with one set of numbers (shared/styles.js erase.says).

## v1.1.552 (2026-12-30)

With a PIN on, a new wallet no longer needs a copy first, one PIN page could not be left, and the wheel of Spin a seed gets fast.

- **Skip for now** stands beside My paper, SD card and Show my words. A page says what it costs, and a hold of five seconds goes on, to the PIN and then straight to the addresses. The wallet is marked: Security and Wallets say that it has no copy yet, and Copy it now makes up for it, until there is one.
- **A wallet that was loaded from the SD card** is not asked where its copy is, since it lies on that card. The page only says to take the card out, and goes on when it is, or with Next.
- **A PIN page that led to itself**: Reset or Delete, then Forgot?, then a swipe up showed the PIN page for ever. Each of them leads back to where it was opened from now (rs_back in main/ui.c).
- **The lock says Locked** in place of Your PIN, so it can be told from a page that only asks for the PIN.
- **Spin a seed**: the wheel took the finger's speed at most, and each further swipe added less than half of its own. It goes exactly with the finger now, and a flick throws it three times as fast, on top of what it had, so hits add up. Hits so short that the touch chip saw them once or twice count by their way. At speed the numbers and spokes give way to a smooth ring, before they flicker or seem to run backwards. A finger that rests stops it, one that only touches doesn't slow it (main/spin_wheel.h, shared/styles.js spin).
- **Another** beside a new mnemonic phrase gives other words, as many, in one tap; the ones before are wiped. The web app had it.
- **The pages of the first setup** have the round shade of every other page now; the settings were read only after them. Your Wi-Fi says Next beside the list of networks, since the password still follows.
- **Reset and Skip for now** share the round button that is held and its ring.
- **New tests**: the wheel with some 40,000 flicks as a touch chip gives them, and every PIN page left by a swipe up.

## v1.1.551 (2026-12-30)

Every single tap wakes the puck once its screen has dimmed. Until now some did nothing.

- **The touch chip went to sleep** a few seconds after the last touch, and a short tap was over before it was awake and had answered. A second tap soon after found it awake. It is told to stay awake now (register 0xFE), again after each touch and whenever it had left a question without an answer (main/touch.c).
- **The guard against wrong readings is as strict, but loses no tap**: with the light down a finger still has to be seen twice, but within a tenth of a second and no longer in two looks in a row (main/touch_path.h).
- **Right after the screen began to dim a tap waited** for the end of that, up to a second and a half in which nothing moved. The light turns round at once now, from where it is (main/light.c).
- **New tests**: short taps with a chip that is awake, one that is waking up and one that leaves looks out, and one tap at nine places at eight moments after the screen dimmed and after it went dark.

## v1.1.550 (2026-12-30)

The pull from the top goes in two steps on the puck, and one page, Timing, has all its times.

- **The first pull from the top stops where the area with the coins does**, however long it is, and holds only the brightness, a straight slider, on every page. A short bar under it says that it can be pulled on: a second pull, from it or just under it, brings Settings all the way down, with the same slider at its foot. One swipe up closes either, wherever it starts. The web app has no lights to stop at, so one pull is Settings there.
- **It is the same part everywhere**: the rounded lower end of a big circle that lies on the page, with its shadow round it (shared/styles.js top_area, main/top_area.c, js/circle.js topArc). Settings comes down as that part too, in the web app as well; on the way its edge gives way to the round shade of the glass.
- **On the slider, sideways moves the light and up or down moves the area**: the first few pixels decide, so pulling no longer changes the brightness by accident.
- **A sign for Wi-Fi** stands beside the brightness on a puck that has Wi-Fi in it: bright while it is connected, faint while it isn't. About says in words whether the puck is online or offline.
- **Settings > Screen > Timing** takes the place of the page Screensaver, with one short word to a row: Dim, Off and QR, in the web app Sleep and QR, in bigger letters. The light goes down and the puck falls asleep at one time now, 30 seconds after the last touch at first; they were two, 20 and 30. Of a pair that somebody had set the longer one stays, so nothing gets dark sooner, and where either was off it is Off. The screen goes dark at least ten seconds after it dims.
- **The page after the first set-up** says "Swipe down twice for settings", and its OK lies near the bottom, as every circle does.
- **Tests** for the pull (where it stops, two quick ones, one swipe up from every place), for the slider, and for the times, with those that every older version saved.

## v1.1.549 (2026-12-30)

Security, before anything new to look at: what is secret leaves the memory once it was used, and a fee can't be hidden behind wrong amounts.

- **What the puck heard is wiped** as soon as it was used, also after Back in the middle and after a message that could not be read: the sound itself, everything ggwave worked out from it, the message and its parts (main/audio_rx.cpp, core/parts.c, components/ggwave/puck.cpp). It had stayed there until the next time the puck listened, and with Seed by sound that is a wallet's words.
- **The words, the passphrase and the seed were kept in one more place**: trezor-crypto's BIP-39 code remembers the last four that it worked out, to be quicker. They stayed there behind a locked PIN too, and after a wallet was erased. That is emptied now each time a wallet opens, closes or is given up (seed_forget in core/keys.c).
- **What stood on the screen is wiped** when its page goes: every text that LVGL gives back (the new main/forget.c), the squares of a private key's code, and the words on a wheel. The lock with a PIN takes everything else along that was typed or picked on the way. Reading and writing the copy on an SD card goes through a piece of memory of its own, which is wiped after it.
- **Whoever makes a payment can't hide a high fee.** A signature of a Bitcoin or Litecoin coin of today's kind says how much that coin holds, and nothing of the others beside it. A dishonest device could ask twice for the same payment, with another amount too low each time, put the two together and burn the difference as a fee. The puck and the web app now keep two short hashes of each payment with more than one coin that they sign, the last 128. The same payment with other amounts is refused, with a sentence that says why. Nothing more has to be sent for that, so a payment by sound is as short as before. If the earlier transactions come along, they decide.
- **The private key's code on the back of an address card** is drawn by the part that draws every other code, js/qr.js: each square is a whole number of the screen's pixels.
- **New tests**: main/audio_rx.cpp itself hears played messages, whole, stopped and spoilt, and the whole memory is searched for them afterwards; the same after a wallet came by sound, was looked at, kept behind a PIN and locked. Before this version both found the words.

## v1.1.548 (2026-12-30)

An address is a page with two sides now, in the web app and on the puck.

- **The area at the top is one part**, a rounded piece that lies on the page with its shadow round it: js/circle.js topArc and the new main/top_area.c, with its sizes in shared/styles.js top_area. It holds only the coins now, bigger.
- **The front**: under the code the address stands on one row, just as wide as the code, with dots in its middle. The code, Copy and Share have the whole of it, as before. What is on it stands below with the coin's name, "0.1 Bitcoin", over "address 1". Send and the eye are big circles that stand still beside the code; a swipe that starts on one of them turns the page like any other.
- **Send on every coin.** On the puck it is new, and opens Sign a transaction. For a coin that can only receive so far it is faint, and says so.
- **The back**: the eye turns the page over like a coin, and the eye there or a swipe up turns it back. It has the path, the whole address in groups of four letters, and a blurred field, with the circle Show key beside the eye at the bottom. What is blurred there is made up: the key is worked out only once it may be shown.
- **The private key** stands on a page of its own, so that nobody takes it for the address, for ten seconds that a ring round the glass counts down. The puck asks for the PIN each time; with no PIN, and in the web app, the question comes first. The key's code is wiped from the page's memory when it goes.
- **Copying or sharing a private key**, in the web app only, warns first and says why, and then takes a circle held for five seconds. The warning goes by itself after ten. What was copied is taken out of the clipboard after a minute where the browser allows that, or at the next touch.
- **Every button is a circle.** On the puck, Update now, Install and Not now were bars; they are circles that fall in at the bottom, as on every other page, and a swipe up may start on them. On the install page Copy is one too. The bar is gone from shared/styles.js, and so is the old list with wide rows, which no page used any more.
- **The bulb has five rays**, evenly round it, in place of four. The one that points straight up was never drawn.

## v1.1.547 (2026-12-29)

A bulb in place of the lights' drawer when the screen dims, and one line near the bottom that says how to wake the puck.

- **When the screen starts to dim, a bulb comes up at the top** for four seconds, over the screensaver and over any page, with "Dimming the lights", or "Screensaver starting" where that is still to come. A tap on it lights it: "Keeping the lights on". The screen then stays bright, through the screensaver too, until the bulb is tapped again, which it can be each time the light would have gone down. The time after which a PIN is asked for runs on all the same. Only on the puck: main/bulb.c.
- **A touch on the screensaver brings two things**: the bulb at the top, and "Swipe up to unlock" near the bottom, where the finger starts, or "Swipe up again to unlock" after a first swipe. Both go by themselves after eight seconds. The drawer with the brightness and the seconds no longer comes there: it is at the top of every page, and under Settings. He goes on between the two, as big as fits, so nothing lies on him. The web app has the line in the same place, and no bulb: the phone has its own light.
- **main/wake.c** has the rules of that touch, the twin of js/circle-wake.js; main/ask.c is only the lights now.
- **Every hold that confirms something takes five seconds**, one value for all (erase.hold_s in shared/styles.js). Changed: Hold to sign on the puck, which took one and a half. Reset, and deleting a wallet, had five already. Holds that open or edit something, like the one on a word, are as short as they were.

## v1.1.546 (2026-12-29)

Speech recognition to try out, on the puck itself.

- **Speech test**, under Settings > Extras > Advanced, on the big puck only: you speak for up to 20 seconds, the puck writes down what it heard, and a word that is wrong is tapped and typed again, or held to erase it. It listens for any words, for the words of a mnemonic, or for the words of a story. Nothing is kept or sent, and no wallet is made of it.
- **It is a program of its own**, esp32/speech, under the GPL-3.0 of its recognizer, Oido 2.0.0, which is copied unchanged. The puck gets it over Wi-Fi when it is asked for (10 MB), checks the SHA-256 of each file against the one built in (main/speech_files.h), and restarts into it. A swipe up, a crash or a power cut all lead back. It has no Wi-Fi in it, and it writes neither to the settings nor to a kept seed.
- **The line that says how to wake the puck stays for eight seconds** instead of five, and a second swipe counts when it is slanted, too. In the web app as well.

## v1.1.545 (2026-12-29)

The screensaver keeps to itself until a finger is there, and Update now is a button.

- **Nothing comes up by itself while nobody touches the puck**: the lights used to come down from the top at the moment the screen dimmed, over the screensaver and on the first screen, and with them a line that said "Swipe up again to unlock" although nobody had swiped. That rule is gone, in main/show.c, main/quick.c and js/circle-show.js. The lights come with a finger, and go again after five seconds.
- **The line says what the next finger has to do**: "Swipe up to unlock" after a tap, "Swipe up again to unlock" after a first swipe, in the web app too and in all its languages. A first swipe on a dimmed screen counts as one now; it used to only bring the light back.
- **One wrong reading of the glass brings nothing up**: while the light is down a finger counts from the second time in a row it is seen, 8 ms later, and an answer of 15 fingers or of a place beside the glass is none (main/touch_path.h).
- **Update now is a filled bar with its words in it**, well apart from "Swipe up to cancel", and so are Install and Not now where an update asks first. One part for all of them: bar_act in main/ui.c, bar in shared/styles.js.
- **What's new** stands over the list of changes on the page after an update, and its lines say what is different for whoever holds the puck.

## v1.1.544 (2026-12-29)

One name for each thing, on every page: Jonemo is the character, the program, the app and the whole platform. The device it runs on is the puck, a big one or a small one.

- **The puck, where the thing in the hand is meant**: On the puck and Play to my puck at making and opening a wallet, Sign on the puck, Hold the puck near the phone, Wipe the puck, Erase the puck, and what is kept on it or deleted from it. Jonemo stays where the program speaks or acts, and for the app on the phone.
- **The same in all eleven languages** of the web app, on the install page, on the pages the puck shows a phone over Wi-Fi, and on the counter's page.
- The names in the code follow: TEXT and W_ names say puck where the text does. Nothing else changed.

## v1.1.543 (2026-12-29)

Bigger letters on every page, on the puck and in the web app. Update now skips the countdown, and what is new after an update stands as a list.

- **Nothing to read is smaller than 18 px on the puck**, and 16 px is the least in a circle, under a sign and beside a code. 12 and 14 px are gone. The web app's small writing has the same share of its round screen: shared/styles.js texts.
- **Where that needed room, the page changed**: shorter sentences for the PIN, the private key, wiping and signing; About has memory and storage on one line each; a story and Phrase or seed? are cut into what fits, the story scrolls; a logo alone has a smaller circle on Colors; a circle at the edge comes further in when its name needs it (main/ui.c map_edges).
- **Update now**: a sign on the countdown after a download, one tap. Swipe up still cancels, and what an update would lose is still asked about first. main/ui.c nv_now.
- **What is new is a list**, with a dot before each point. main/ui.c news_page.
- **Fixed in the web app, on Send**: what went wrong was written over the fee and the circles. It stands in the fee's place now, until a tap or a letter. All of it stands beside the amount.
- **About with the frame rate on** shows that instead of memory and storage. There was no room for both.
- **The install counter lists the last ten installs**, each with its version, puck, way and time in UTC, and GitHub sends it to its server by itself: .github/workflows/send-counter.yml, once its two secrets are there. install-counter/README.md.

## v1.1.542 (2026-12-29)

Updates and Wi-Fi: turning them on leads to it, the setup asks about it, and after an update Jonemo says what is new. On the keyboard the likelier keys are easier to hit.

- **Turning on Check for updates or Auto update without a Wi-Fi leads into connecting**: the networks round it, then the password. The switch goes on once Jonemo is connected. Until then both show as off, and leaving halfway says why: updates come over Wi-Fi. Check for updates showed as on before, with nothing to look over. main/ui.c net_wants.
- **The first setup asks about Wi-Fi**, after the clock: it brings new versions and amounts, and Jonemo works without it too. Not now and Yes are equally big. main/ui.c net_offer.
- **After every update a page says so**: the new version, the one before and up to three things that are new, with OK. It comes after an update by itself, by a press and from a file alike, and stays until somebody has seen it; the line that stood there before was gone after six seconds. The lines are in shared/news.js, one to three for each version, and a version without them can't be made (tools/news_data.mjs).
- **Ten keys in the first row of the keyboard**, q to p, each a little narrower, in place of q and p in a row of their own. What is typed has more room beside it for that: rows a quarter wider.
- **The key that is likelier next is easier to hit**: where one key's place ends and the next one's begins moves with every letter, while the keys stand still, and a press on the middle of a key always gives that key. For the words of a seed it goes by the words that still fit, and a letter that leads to none gives its place away. In one's own text it goes by a small table of which letter follows which, counted in the words this project has itself (shared/letters.js, made by tools/letters.mjs). A passphrase and a Wi-Fi password have plain, equal places. Nothing that is typed is kept or learned from.
- **Moving keys** (Extras > Advanced): with it on, the keys themselves get wider and narrower, to compare. Off to start with. main/keyboard.c aim, shared/styles.js typing.aim.

## v1.1.541 (2026-12-29)

One keyboard for everything that is typed on Jonemo. The web app keeps the phone's.

- **Your own text**: the keyboard in place of a ring of letters along the edge. A long text goes on over three rows, up to about 1,200 letters, with capitals, digits and every sign. A tap on the text, or a finger along the space bar, puts the place of the next letter where it touches.
- **All of it once more before it goes on**: the whole text on a page to hold beside the paper, and a tap on a word leads back to that place. One other letter is another wallet.
- **The words of a seed**: only the letters that lead to a word can be pressed, and as soon as three words or fewer fit they stand there to be tapped. Before that a tap on their number, or on All words, opens the list. Erase with nothing typed brings the word before back.
- **All the words of a seed on one page**, numbered as on the paper. A tap on one types it anew. When the words don't make a valid seed it says so there; until now all of them were lost and had to be typed again.
- **A passphrase can be typed on Jonemo**: Add passphrase on the page with the number, after a text or words were typed. It shows the new number. The eye hides the letters.
- **Wi-Fi without a phone**: Jonemo lists the networks round it and takes the password on the keyboard. After a wrong one the letters are still there to be put right. Another network takes a name that isn't in the list, and Set it on my phone leads to the page as before.
- Extras > Advanced > Keyboard is gone on both, as it was there to try the keyboard. main/keyboard.c, shared/styles.js typing.

## v1.1.540 (2026-12-29)

Every text on the screens stands in one place, and capitals come from their setting alone.

- **One place for every text**: shared/words.js, 609 sentences and names, for the web app and Jonemo. No screen has words of its own in its code any more: js/ names them (TEXT.group.name), and esp32/tools/words_data.mjs makes core/words_data.h of them for Jonemo (W_GROUP_NAME). What both say is written once.
- **node tools/words.mjs** finds a text that is written into the code, one that nobody uses any more, one that stands there twice and one in capitals, and fails. tools/lang.mjs takes the web app's texts from the same file.
- **Capitals follow Settings > Extras > Advanced > Capitals**, and nothing else does it: Write on paper, On the phone and On Jonemo had them always, and so had the titles of the web app's pages of words, in every language. With the setting on, the titles have capitals as well as the names of the circles. Sentences stay as they are.
- **Spin a seed says the right numbers**: a wheel of 32 numbers, 5 bits a spin, 26 spins for 12 words and 52 for 24. It spoke of 16 numbers and 32 or 64 spins; the wheel itself was always right.
- **The languages know the newest texts**: Dim screen, Screen off, Press to cancel reset, Swipe up again to unlock, New colors.

## v1.1.539 (2026-12-29)

Waking up, the first setup and Reset say what to do, and do it the first time.

- **Two swipes always wake Jonemo up**, however slow or quick they are and however long he waits between them, as long as the lights still show. A quick swipe reached the page as a first and a last point only, and was not looked at again when the finger was gone; and a sheet on its way back up didn't count as there. A swipe that starts on the row of seconds counts too. Under the sheet it now says Swipe up again to unlock, in the web app as well. main/ask.c, js/circle-wake.js.
- **Require PIN counts from the start of the screensaver**, and from the dark where there is none. He plays on while it locks, and the second swipe leads to the PIN. A show that was started by a tap locks nothing.
- **A longer time needs the PIN**: OK comes at the side, and it counts once the PIN was right. A shorter one counts at once. The page says that the PIN is always asked for before signing.
- **Reset counts down from 20 seconds** in place of 5, and says meanwhile what is lost: you will need your original words, or you will not be able to restore your coins. The button is Press to cancel reset. The same in the web app. shared/styles.js erase.
- **The first page of the setup**: Can you see this? lay on the line under it.
- **After the setup a page shows the two swipes**: down from the top for settings, up from the bottom to go back.
- **The clock has a year**, over the month. It was guessed from the date before. main/clock.c.

## v1.1.538 (2026-12-29)

The PIN pages of big Jonemo say what they wait for, what they do and what comes next.

- **Pages that wait for the SD card go on by themselves.** Now take the card out and No SD card have a line with three moving dots, and as soon as the card is out or in, the next page comes. Putting one in on No SD card did nothing before. The same page is used by Backup and the voice recorder, and it says when a card can't be read or holds another wallet. main/ui.c card_page, waits_line.
- **One page for a new PIN**, in place of Six digits and Another length: At least 6 digits, and once there are six, More digits, more secure. OK is gray until then. A PIN of exactly six is checked with the sixth digit wherever it is asked for, a longer one with OK, and the page doesn't say how long it is. Four or five digits can't be set any more; one that was set with 1.1.537 goes on opening.
- **Every digit has its dot**, closer together when there are many, with their number beside them. They stopped at eight before.
- **OK and the backspace are two circles that always stand in the same place**, low in the middle, OK left and backspace right, in the color of the keyboard's OK. The numbers fall onto them and never under them. The backspace, a tiny sign before, is gray while there is nothing to take back. In Number grid the 0 is between the two. main/pin_ui.inc, circles_deal.
- **While the ring runs it says what is done**: Hardening your PIN when one is set, Checking your PIN when it is asked for. The numbers are gone meanwhile.
- **Your PIN is on says what forgetting it means**: Jonemo can then only be reset, and only the copy of the words brings the wallet back.
- **OK on every page that ends something**: Your PIN is on, New PIN set, The PIN is off, Erased and the others round the PIN. A swipe up does the same.
- **Looking for a new version, Joining and Starting Wi-Fi** have the moving dots too.
- **Who has a setting stands in one place** (shared/settings.js on): the web app no longer reads the ones for lights and dimming, which only Jonemo has. Nothing looks different.

## v1.1.537 (2026-12-29)

A PIN code for big Jonemo. It is off until it is turned on, and nothing kept is touched before that.

- **PIN code** (Settings > Security, big Jonemo): six digits to start with, or Another length: four or more, ended with OK, and the length isn't shown. The numbers fall onto the page like marbles, in another place and another size each time, so that a finger's way over the glass tells nothing. With Number grid they stand in rows instead, 1 to 9 and 0, always in the same places. main/pin_ui.inc, core/pin_deal.c.
- **It can only be turned on once the 12 or 24 words are written down**: three of them are asked for, or the copy on an SD card is read back.
- **Where it is asked for**: at each start, after the screen has been dark for as long as Require PIN says (at once to five minutes, 30 seconds to start with), and always before signing, showing or copying keys, and changing wallets. Between those, addresses and amounts are shown without the keys, which are put away again right after each use.
- **Wrong ones**: after each there is a wait, 30 seconds at first and ten days before the last try, which goes on over a restart. The tenth erases what is kept. Forgot PIN leads to the same erase at any time, with the five seconds and the countdown of Reset. The wallet is then made again from its words.
- **How it is kept**: one random key locks every wallet (AES-256-GCM), and the PIN, worked through 2 MB of memory for about two seconds (scrypt), locks that key. Nothing is burned into the chip. The power may go at any moment while a PIN is turned on, changed or turned off: tried at every single write, and the wallet was always there. docs/STORAGE.md, main/pinstore.c, tests/pin.
- **Random numbers** are drawn with the chip's own noise source switched on when Wi-Fi is off. main/main.c.

## v1.1.536 (2026-12-29)

The menu is put in order, and Reset has a page of its own. The same on the web and on big Jonemo.

- **Settings has five circles**: General, Security, Face, Screen and Extras, and the lights below them on big Jonemo. General holds About, Software update and Reset. Screen holds Colors, Screensaver, Rotation, Flat look, Invert colors and Mirror. Extras holds Word list, Sound and Advanced too, and Advanced now has Capitals, Frame rate, the Simulator and the Keyboard. shared/menu.js.
- **Reset** (Settings > General): two switches, Erase device memory and Erase SD card, both off whenever the page is opened, and one button that works as soon as one of them is on. Then it says what goes. Hold the button for five seconds while the ring fills; a finger that lifts too early empties it. After that it counts down from 5 with Cancel in its place, and nothing is erased before 0. The card is erased first, and if that fails the memory stays. It takes the place of Factory reset, Delete the seed and Erase the SD card. On the web there is one switch. js/circle-reset.js, main/ui.c rs.
- **One wallet can be deleted by itself** on the Wallets page (big Jonemo), with the same five seconds and the same countdown.
- **Face has Show face and Show tips.** Without a face his eyes are gone everywhere and his show doesn't start; the tips go on in words.
- **About** (big Jonemo) shows the version, free memory and free storage, and the frame times while Frame rate is on.
- **Gone**: Dome and its page Shading, whose look is now fixed, and the ear buds. What was set before in the menu is carried over.
- **Texts and tips** that named an old place name the new one, in all ten languages.

## v1.1.535 (2026-12-29)

One page for every update, and a tapped circle grows until it is the page.

- **One update page** (big Jonemo), whoever finds the new version: a press on Check now, or Jonemo himself, at a start, in use or from the dark. It comes down from the top until it covers the screen, with the ring round the download and round the countdown. The sheet that came down half way is gone. Without Auto update, or with a wallet open that the restart would close, it says Install and Not now in place of the countdown. A swipe up asks whether to cancel, and then the page from before is back. While somebody signs, listens, types, makes a wallet or shows a code it waits out of sight. The countdown is 30 seconds when he found it himself, 10 after Check now. main/ui.c nv, upd_fits.
- **Tapped circles grow** (web app and big Jonemo): the circle gets bigger until it covers the screen and is the page, and going back it shrinks into its place again, under the finger if a finger does it. What is pulled still slides: Settings from the top, both ways. shared/styles.js grow, js/circle.js growing, main/film.c grow_row.
- **Dim screen ends in Never** in the lights too, as on Settings > Screensaver, in place of Always on.

## v1.1.534 (2026-12-29)

After a new version Jonemo stays lit.

- **The screen stays on after an update** (big Jonemo). He started lit and said which version it is, but then his usual times ran, so with nobody touching him he was dark again a minute later, which looked as if he had not come back. Now he stays on until somebody touches him, or for ten minutes, and his times count from there. main/ui.c upd_lit.

## v1.1.533 (2026-12-29)

Fewer and rounder times on Settings > Screensaver, and one name for the same setting.

- **One list of seconds for all four rows**: 5, 10, 15, 20, 30, 60, 90 and 120. Start screensaver has all of them, Dim screen starts at 10, Screen off at 20 and Show QR at 30. A time that was set before and is none of these becomes the next longer one. Where Screen off and Dim screen are the same it dims first, and goes off ten seconds later. Screen off and Show QR start at 60 on a new one. shared/settings.js sleep_s.
- **Dims in is called Dim screen** in the lights (big Jonemo), as on Settings > Screensaver: it is the same setting, with the same seconds and the same words.

## v1.1.532 (2026-12-29)

New versions come while Jonemo is in use, with a sheet that says so, and a start in the dark finds its light again.

- **Check for updates and Auto update** (big Jonemo), two switches on Settings > Software update, in place of the choice of three. Check for updates, on for a new one: he looks at the start and about every minute, also while he is used, between two touches, and loads what is new. Auto update, off for a new one: it goes on by itself too. Auto update turns the first one on, and goes off with it. A choice made before stays what it was: Yes is both, Ask the first alone, No neither. The button is called Check now. shared/settings.js upd_look, upd_auto.
- **A sheet comes down over the page** when there is a new version, as the lights do: its number and how far it is loaded, then "Installing in" and 30 seconds, and a swipe up calls it off. Without Auto update, or where something would be lost, it says Install and Not now instead, and waits as long as it takes. Never over listening, signing, typing or a code: there it waits out of sight. After Not now the same version stays away for some hours. main/ui.c pop.
- **No updates in the dark any more.** The screen comes on, with all of its light, as soon as a new version is found, and after the restart it says which version it is and goes dark at its usual times.
- **A dark start had no light.** After an update in the dark a touch woke the screen with the light at zero, so it looked dead until it was unplugged. The brightness that is set is now there from the start. main/main.c.
- **The small Home on his cap and on Invert colors** has its arc on top, where Home has it. shared/styles.js, js/avatar-draw.js, js/circle.js.

## v1.1.531 (2026-12-29)

A letter keyboard to try, lights with one control for the time, and an easier way to wake him.

- **The letter keyboard, to try**: Settings > Extras > Advanced > Keyboard. A round keyboard for a round screen: a to l stand in the widest row at the middle, and q and p over w and o, so every key gets a little more room. A letter rises over the finger, a finger that slides changes it, and it is taken when the finger lifts. Capitals, numbers, signs, space and erase are there. Nothing that is typed is kept. shared/styles.js typing, js/circle-keyboard.js, main/keyboard.c.
- **The lights without their bulb** (big Jonemo): after the last number of "Dims in" the light simply stays on. The times are 10, 20, 30, 60 and 120 seconds, then Always on; a step back brings the numbers again. A time that was set before and is none of these becomes the next longer one. A light that was left on by the old bulb no longer stays on unseen: the time that was set counts again. Dim screen on Settings > Screensaver is the same list. shared/settings.js dim_s, main/ask.c.
- **Waking him**, over the screensaver: the first swipe, up from below or down from the top, brings the lights (in the web app the words) and they stay, as after a tap. The second one, up or down, wakes him. So do two quick taps and one long pull from the top. He is then back on the page he fell asleep on, and nothing hangs there. A tap beside the lights sends them away, and touches on them only set them. shared/styles.js show.ask, main/ask.c, js/circle-wake.js.
- **Sharper on a phone** (web app): it draws with every dot the screen has, where it used two thirds of them on phones with three to a point. Letters and edges are clearer. If a phone is too slow for that, it draws with fewer while things move and with all of them again as soon as they rest. shared/styles.js sharp, js/circle.js sharpStep.
- **It dims when it says so.** The screensaver used to keep the light on until its first show was over, whatever the times were. Now it dims and goes dark at the seconds that are set, and stays lit only with Always on. The lights no longer come up by themselves when it starts.

## v1.1.530 (2026-12-29)

A fix for the big Jonemo: Settings and the sheet with the lights no longer stay on the screen together.

- **The lights can't be in two places.** Settings has the lights at its foot, and a touch brings the same ones up over the screensaver. When the screensaver came over Settings, both moved them at once: the sheet stayed half way down over Settings and would not close until a restart. The lights now belong to one at a time. The screensaver takes them when it starts and gives them back when it ends, and they are at the foot of Settings again, with what was changed meanwhile. A pull from the top over the screensaver now only wakes him where the page under it is Settings; over any other page it brings the lights as before. main/ask.c, main/quick.c.
- **The brightness holds at 50%.** It goes in steps of 5% as before, and the middle one keeps the finger for longer than the others, so it is easy to find. shared/settings.js brightness catch.

## v1.1.529 (2026-12-29)

What comes from above comes on every page, the lights have a new face, and every carousel has the same shading.

- **A pull from the top works on every page**, not only on the first screen. On the big Jonemo it brings the lights and, further down, Settings; in the web app, which has no lights, Settings at once. A push up goes back to the page it was pulled over. In the middle of making a wallet or a payment it stops at the lights, which give a little. Not where a finger types, turns or plays, the camera looks, Jonemo listens or signs, or a code fills the glass. shared/styles.js quick and shared/menu.js sheet.
- **The first screen shows where that comes from.** After the opening the sheet hangs down a little, sways, and hides behind the top, his eyes on it; a touch ends it at once, and the web app does it once a day at most. Then an arrow with "Swipe down from the top.", at each start until something was pulled down once. Turning Tips on brings it back. shared/styles.js home_top.
- **A home bar at the top of the first screen**, along the rim, and both home bars rest now: they fade after three seconds, and any touch brings them back. A push up works all the same while the bar can't be seen. shared/styles.js home_bar rests; bottom 0 there keeps the one at the bottom in sight.
- **The lights**: the sun is the knob of the brightness, and the bulb stands alone in the middle under it, filled while it is on. On, it says "The lights stay on"; off, "Dims in" with the seconds. The words around it are gone.
- **One shading for every carousel**: the seconds, the letters, the languages, the coins and the words of a story turn and fade alike, with smaller numbers, softer edges and a swipe that carries further. A narrow number beside a wide one, as the 1 beside Off, stands nearer and can be read. The device now settles on a number softly. shared/styles.js carousel.
- **More coins is called Other coins**, in every language.
- A finger that pushed Settings up saw a bare page under it until it let go; the page is there from the start again.

## v1.1.528 (2026-12-29)

The circle at the bottom is gone from every page, and the big Jonemo no longer gets stuck when a page comes up under a finger.

- **A thin curved bar, the home bar, stands where the bottom circle was**, on every page but the first screen. It lies on its page and moves with it, so nothing appears late when Settings has come all the way down. A push up from the bottom, short or long, is always one page back; a tap on the bar does nothing. The circles come to rest just above it. The circle comes up only while a coin is held that can be dropped there, and on "Hold to sign". shared/styles.js home_bar.
- **Never stuck.** When a page came up by itself while a finger was moving another one, such as what a look for a new version had found, the way there never ended: a piece of the page stayed in sight and nothing could be pressed until a restart. A finger that moves a page is now followed to its end whatever happens to that page, the new page is then simply there, and no page comes up by itself while a finger is on the glass. A check moves thousands of fingers at random over the first screen, the lights, Settings and the pages near them.
- **His face is one piece**: a circle taken over him passes in front of all of it. Until now his eyes stayed in front while his cap, headphones and mouth went behind.
- **The switch Guide is called Tips**, in every language. It stays on or off as it was.

## v1.1.527 (2026-12-29)

Dash has its amount, the coins go round, and no page of words has to be scrolled.

- **Dash shows what is on an address.** The service that was asked is behind for Dash and knew only some of an address's payments. Dash's own, insight.dash.org, is asked now, by the web app and the devices, also for the coins to spend and to send a payment. It has no answer on fees, so those are 1, 2 or 5 of the smallest unit a byte; 1 is the least that Dash passes on.
- **The coins on an open address go round**: after the last comes the first, on the top arc and on the code. The place where they start again can be seen and felt: more room there with a small line in it, a finger has to pull harder, and a flick stops.
- **So does every row that is turned sideways**, the seconds of the screensaver and of the lights, the shading and the swap tray, from four items on (shared/styles.js carousel.seam). The time and the way Jonemo hangs go round without an end, as before.
- **Your Wi-Fi** says in one short sentence what Jonemo uses it for, so nothing on that page moves or shows a bar any more. A check now goes over every page of words on the devices, with each text it can get: all of it is in sight.
- **Looking for a new version by itself**: when a download that nobody asked for broke off, the next look came only six hours later. It comes after a few minutes now.

## v1.1.526 (2026-12-29)

The first screen has nothing at the bottom, his head moves as one, and what hangs at the top is what comes down.

- **The first screen** is only him and the circles. The piece of circle at the bottom and its smile are gone, since there is nothing to go back to. The circles come to rest on the rim of the glass itself.
- **Every circle can be tapped again**: on Settings the lights took the touches of the circles beside them, Colors and Rotation above all. They have only their own round foot now. A check goes over the whole area of every circle on every screen.
- **He moves as one**: when he makes room, points or goes into the screensaver, his cap, hair, headphones and tie go with his eyes, in place of fading or staying behind. The cups of the headphones are no longer cut off flat by the cap.
- **The lights over the screensaver** go away again: by a tap beside them, a swipe up, or by themselves.
- **Pulled down while he plays**, they come on down under the finger, the same sheet with the same shading, whatever page is behind it. Until now the last page came in their place. He is awake at once; on the first screen, further down is Settings. Elsewhere they go up again and the page is there. In the web app, which has no lights, Settings comes at once.
- "Pull down to wake" no longer stands at the bottom. On the devices the edge of the sheet says it; in the web app the words are at the top, beside the edge.
- **The wave is a string again**, a line from side to side, wherever sound is heard or shown: the pages that listen, picking the microphone, the voice recorder and its recordings, on the web app and the devices. It lies still in a quiet room. How loud the room and the microphone are by themselves is measured all the time, and only what is louder than that moves it, in the shape of the sound itself (shared/styles.js wave). What Jonemo hears a message with is unchanged.

## v1.1.525 (2026-12-29)

The big Jonemo can listen again when a payment is to be signed.

- **What was wrong**: listening asked for 2.6 MB of memory in one piece, each time it started. The pages that come from the top since 1.1.523 keep more pictures, and looking up amounts on the Wi-Fi since 1.1.524 leaves the free memory in smaller pieces, so there was sometimes no such piece left: "Not enough memory".
- **Listening has memory of its own now**, from the start of the program to the end, so nothing else can take it. It is 0.96 MB: ggwave kept room for messages three times as long as any it can hear (components/ggwave/puck.cpp). ggwave itself is unchanged.
- A sound whose end goes by unheard is given up after 9 seconds in place of 26, and the next one is heard again.
- **Signing comes first**: whatever is on the Wi-Fi by itself lets go of it when listening starts, and nothing goes there until the first screen is back.
- The pages kept for a quick way back give their memory to the avatar maker when it needs it.
- Every build is now checked on a copy of the board's memory: hundreds of steps through all screens, with listening again and again, and messages of every length played and heard.

## v1.1.524 (2026-12-29)

The addresses page says what is on an address in one row with the coin's logo, and the devices know it too.

- **The amount, then the logo**: 0.1 and the coin's logo in place of its letters, centered as one, with "address 1" under them. Two rows in place of three, and the arc over the code is always the same height. When the amount isn't known the logo stands there alone; nothing says that it is being checked or that it couldn't be.
- **The coins beside it** stand next to the row, faint, and move with a finger from their place beside into the row. For a long amount they make room, and near the edge of the glass they go. A very long amount gets smaller letters first, then fewer digits after the point; it is never rounded up.
- An amount that was seen a while ago, and couldn't be asked about since, is paler.
- **Both devices look the amounts up** over the Wi-Fi they were told, at the same sites as the web app: mempool.space, litecoinspace.org, publicnode.com and blockcypher.com, for Bitcoin, Litecoin, Ethereum, Dogecoin and Dash. Only the public address is sent. With no Wi-Fi there is no amount, and everything else is as it was. What was found is kept in memory alone, never in the flash.
- The big Jonemo asks while the page is up. The small one has no Wi-Fi in its main program, so its updater asks once the screen is dark, and the amount is there the next time. That needs the updater of this version, which only a cable can put on (jonemo.com/install).
- **One source**: shared/amounts.js says where each coin is looked up, for js/wallet.js and for main/amounts.c.
- The page about why Jonemo is safe says what the Wi-Fi is for now.

## v1.1.523 (2026-12-29)

Everything comes from the top, on the web app and both devices.

- **A page is one stiff sheet.** It comes down from the top edge over the page that is there, gives a little as it lands, and Back lifts it off again, with the page under it as it was left. That goes for every page, by a tap or by a finger.
- **Settings hangs over the top of Home.** A pull from the top half of the glass brings it down with the finger. A push up anywhere on a page, or a tap on the bottom arc, sends it back.
- **On the devices the lights are its lower edge.** The first part of the pull shows the brightness, the bulb and the seconds: let go there and it stays, so that they can be set. Pull further and the rest of Settings follows, on the same sheet, with the lights at its foot. The brightness circle is gone from Settings; the web app still has no lights.
- **One bulb and one line of words** say what the light does: Keeping the lights on, or Dimming in 30 seconds. The number is a wheel there and then.
- **The same pull ends the show**: the page comes down over him.
- **The guide** says it in one line, Pull down from the top for settings, under a wide sign at the top that moves down now and then until it has been done.
- The bottom arc and his smile lie on the glass and stay in their place; they take the colors of the sheet as its edge goes past.
- **One source**: shared/styles.js sheet has every number of it. The page draws it in js/circle.js, the devices in main/film.c and main/quick.c; the wipe with words, circles and wheels in it is gone from both.
- The small Jonemo has the circles of Settings ready, so that they fall as on the big one.

## v1.1.522 (2026-12-29)

A new wallet starts from a silly story instead of a poem, on the web app and both devices.

- **Make a story**, where Make a poem was: four short sentences about somebody, a thing and an animal, which hang together. 12 words take one story, longer seeds two, one after the other. 20 choices make one, 128.5 bits at the least; two have 256.7. No word of a story is one of the words of a seed, except little ones such as "the" and "was".
- **Another word follows everywhere.** A tap, a roll or the big wheel on a word works as before. When the animal or the name changes, every place that says it again changes with it, and so do "she" and "he", "a" and "an". A few words that belong together, such as "was married to", turn as one.
- **Wallets from older poems stay as they are.** The way from a text to its seed is the same: type an older poem and its 12 words come back.
- **One source**: shared/story.js has the sentences and all words, for the page (js/story.js) and for the devices (core/story.c, core/story_data.h). It takes the place of the dictionaries folder and core/poem_data.c. tests/host/story-check.mjs holds the two against each other. "BIP39 words in the poem" is gone from Settings.
- **A story is shown whole**: when it is long for the circle, its letters get a little smaller and its rows are broken evenly, before it has to be moved with a finger.
- The picture that a link to Jonemo shows has a story and the new page of addresses in it.
- All eleven languages say story.

  Samples, 12 words:
  1. Lavinia the feisty ambassador polished a hopping monocle in Vietnam. It begged for parachutes and adored a haunted lemur. So she filled it with fluorescent bracelets. By Monday the lemur was a philosophical pirate and Lavinia yelled at a unicycle.
  2. Ursula the Victorian detective interviewed a philosophical lullaby in Hamburg. It ate goblets and listened to a gorgeous mastiff. So she distracted it with bubbly dirigibles. By Thursday the mastiff was a broody chancellor and Ursula waltzed with a papaya.
  3. Bridget the caffeinated jockey interviewed a nomadic stethoscope in Montana. It reeked of wrenches and listened to an eccentric mackerel. So she taught it to juggle crunchy sombreros. By Saturday the mackerel was a speechless exterminator and Bridget eloped with a thimble.
  4. Harriet the playful exterminator serenaded a flamboyant casserole in Melbourne. It smuggled pendulums and belonged to an embarrassed crab. So she distracted it with marinated cellos. By Monday the crab was a mischievous zoologist and Harriet sued a gargoyle.
  5. Felix the thirsty gladiator befriended a mischievous radiator in Verona. It begged for escalators and was married to a Victorian falcon. So he bartered it for nostalgic sofas. By Wednesday the falcon was an optimistic governor and Felix sued a detector.
  Samples, 24 words:
  1. Irene the spooky plumber met a clumsy voucher in Uruguay. It juggled quiches and flirted with a poetic llama. So she distracted it with competitive carafes. By Wednesday the llama was an offended optician and Irene waltzed with a kimono. Andrew the dramatic negotiator married a talkative crayon in Edinburgh. It begged for tiaras and flirted with a diligent porcupine. So he pelted it with minty thermoses. By Tuesday the porcupine was a pessimistic jockey and Andrew napped in a kilt.
  2. Miranda the ecstatic designer polished a futuristic mitten in Atlanta. It ate meteorites and belonged to a whimsical beetle. So she filled it with celebrated kennels. By Sunday the beetle was a speechless swimmer and Miranda proposed to a periscope. Walter the psychic treasurer tickled a muddy taco in Melbourne. It ate garlands and impersonated an ambitious cheetah. So he bribed it with turquoise macaroons. By Tuesday the cheetah was a prestigious butler and Walter napped in a hinge.
  3. Cornelius the nostalgic banker invented an amphibious projector in Detroit. It licked fountains and adored a jolly woodpecker. So he taught it to juggle timid cubicles. By Sunday the woodpecker was a sentimental tailor and Cornelius was stuck in a custard. Henrietta the reliable sommelier befriended a golden sprinkler in Bangkok. It was obsessed with trampolines and barked at a pessimistic spaniel. So she taught it to juggle adventurous boomerangs. By Saturday the spaniel was a quirky diplomat and Henrietta eloped with a cravat.
  4. Timothy the grateful accountant polished an acclaimed futon in Ontario. It begged for cucumbers and belonged to an immortal octopus. So he bartered it for sneaky souvenirs. By Wednesday the octopus was a poetic astronaut and Timothy dated a tango. Eleanor the meticulous editor stole an ambivalent jukebox in Chicago. It ate fajitas and barked at an illustrious halibut. So she pelted it with disappointed comets. By Tuesday the halibut was a misunderstood gladiator and Eleanor waltzed with a marionette.
  5. Imogen the grinning soprano polished a humming telescope in Phoenix. It licked escalators and listened to a bilingual mastiff. So she filled it with smitten barricades. By Tuesday the mastiff was a sarcastic cobbler and Imogen waltzed with a chisel. Andrew the disappointed pharmacist flattered a psychic pamphlet in Bavaria. It was made of terrariums and listened to a punctual barnacle. So he filled it with diplomatic statues. By Saturday the barnacle was a cunning hermit and Andrew proposed to a kayak.

## v1.1.521 (2026-12-29)

A simpler page of addresses, wheels that turn away into the shade, and new versions that come by themselves while nobody uses Jonemo.

- **The page of addresses has everything at its top**, on the web app and both devices: the coin with its neighbors beside it, and "address 1" under it, on an arc that is the bottom arc turned over. The code is in the middle and its address is written under it. A swipe on the page up or down goes to the next address, and one to the side goes to the next coin. The number wheel at the bottom is gone. On the web app the amount stands there as a line of its own, and with none known the arc is a little shorter. A long address is written in three rows.
- **The wheels are shaded from the middle to the edges**, on all three: the one in front begins to get darker at its own sides, the ones beside it can be seen but are not in the way, and there are fewer of them (shared/styles.js carousel shade). It is one wheel, so it is the same on every page.
- **Jonemo looks for a new version while he is on**, about once a minute, when nobody has touched him for two minutes; before, he looked when he started. When there is one he takes it by himself: over his show, or in the dark without a light, and he stays dark after it. A touch stops it. He never does it in the middle of something, or while a phrase is not kept yet. Without a connection he asks less and less often, up to an hour. The Wi-Fi is off in between. The small one has to start again to look, so it does that once an hour, in the dark.
- **Escape on Home, inside another page, asks that page to make Jonemo small again.** Everywhere else it goes back, as before.
- **About has a link to aftpeople.net** when Jonemo is opened on a page of his own.

## v1.1.520 (2026-12-29)

His hands let go again, the lights are at the top of Home, his eyes have the page's colors, and an update downloads faster.

- **His hands are never left hanging.** When his waking up was cut off while he stretched, his arms were never put away: they stood there and trembled in every show after that, whatever he did. Now they go whenever he stops waking up, however that comes, and a new show begins without them (main/show.c, js/circle-show.js). A test cuts thousands of shows off at any moment, lets others run for hours, and looks at his hands at every step.
- **One place for the lights, on Home and over his show**, on the devices: a tap at the top of Home, or a touch on his show, and an arc grows out of the top edge, the bottom arc turned over, with the brightness, the bulb and the seconds until it dims on it. It is the same part in both (main/ask.c), and the brightness is narrower now, so that it lies on the arc. It stays while a finger slides or turns something, and shrinks back up after a touch under it or five seconds. It also comes up by itself when the screen starts to dim, on Home and over his show: untouched, it goes again and the screen goes off as set; a touch on it brings the light back and does what it does at once. The button that stood on Home, with Invert colors and Colors on it, is gone, on the web app too; both are in Settings.
- **His eyes are in the page's own two colors, in every palette**, on the web app and both devices: the ball is the light one, the pupil the dark one. Until now the balls were almost white everywhere. The link picture follows.
- **The bulb stays as it was left.** Pressed, the lights stay on until it is pressed again, on every screen.
- **Brightness goes in steps of 5%**, wherever its slider is. The knob goes with the finger; the light and the number go in steps.
- **The update page has two lines under the per cent**: how much is here, of how much, and how fast it comes; and how long it still takes, which is empty until that is known. While it downloads the light stays on and his show doesn't start, unless nothing has come for a minute.
- **A download from GitHub is several times faster on the big one**: the Wi-Fi no longer naps between two packets, and more is under way at once. The small one no longer naps either.
- **Screensaver is on the first page of Settings again**, Update software is called Software update, and Look now on it is Check now.
- **The circles of Settings are a little smaller**, so that all of them have room.

## v1.1.519 (2026-12-28)

- **The words he says are as big as before.** In 1.1.518 of the web app they came out tiny.

## v1.1.518 (2026-12-28)

No word lies on the shaded edge of its circle any more, on the web app and both devices.

- **The words in every circle keep off its shaded edge**, by exactly as much as that edge is wide: one number for both (shared/styles.js dome edge), so where the shading gets wider or narrower, the words follow. A name that doesn't fit goes to a second line, or gets a little smaller. The circles are as big as before, but for a few with a long name.
- **"I have a wallet" is on two lines on a Mac too.** The web app measured its words in very big letters and worked out the small ones from that. A Mac sets big letters closer together, so the words came out wider than planned and ran up to the edge. They are now measured at the size they are drawn.
- **A coin's name stands a little higher in its coin**, and a long one in a small coin is a little smaller.
- **A circle that peeks in from the edge comes in as far as its name needs**, which shows most in languages with long words.
- **A page that has Jonemo in a frame knows when it can be reloaded**: Jonemo tells it whether something in it would be lost, yes or no, and never what (js/update.js). A phrase or a key, words being typed, a payment being checked, a game and a recording all count as yes.

## v1.1.517 (2026-12-28)

The first screen's two circles fall like all the others, on the web app and both devices.

- **Create a wallet and I have a wallet fall and lie on the bottom arc**: after the opening, once he has come in, they drop in from above, bounce and roll down until they lie on the arc, with the same gravity as on every other screen. Until now they grew out of him and stayed a little higher up. They are as big as before, and still look like cheeks beside his smile. Your wallet and Addresses, with a wallet open, do the same, and so do the circles of a device that keeps a wallet.
- **The two small balls of the opening have the colors of the two circles on the devices too**, as on the web.
- **The logo on his cap is a tiny bit lower**, and so it is on the caps of Create avatar.

## v1.1.516 (2026-12-28)

- **Another page can carry the circle.** What shows in a frame ends at the frame's edge, so a page that has Jonemo in one can now carry the whole frame: Jonemo tells it when the circle is about to come in and how it falls, and when his show begins and ends, with the place of the circle in the frame (js/circle-framed.js). Nothing else is told, and nothing of what is on the screen. The page answers that it brings the circle in, that it has landed, or that his show is over. Without an answer in 0.3 seconds the circle comes in by itself, as in 1.1.515.
- **No faint box round the circle in a frame**: its soft shadow ended at the frame's straight edge, and is left out there.

## v1.1.515 (2026-12-28)

- **On another page, the circle comes in whole.** In a tab of aftpeople.net it fell in from above, and the edge of its frame cut it off as it fell and as it bounced. In a frame it now comes up from its middle to its full size, with the same fall and the same bounces, and never goes past the edge (shows in js/circle-place.js). On jonemo.com it falls in from above as before.
- **The logo on his cap stands in the middle of the space over the visor**, a little smaller, with room all round it, where it touched the visor (shared/styles.js clothes). On the caps of Create avatar it stands there too, at every size and turn of his head.
- **His eyebrows stay whole in the show** when he comes right up to the glass to look at you: he comes a little less close, 1.9 times as big where it was 2.15.

## v1.1.514 (2026-12-28)

- **The update screen tells the time left in steps of 5 seconds**, where it was 10, on the big and the small Jonemo: about 25 seconds remaining, then 20, 15, 10 and 5. From a minute on it still says whole minutes. It counts down calmly and goes up again only when the download got slower by more than 11 seconds, as before (nv_time in esp32/main/ui.c). The screen belongs to the version that is already on Jonemo, so it shows from the update after this one.
- **Invert colors turns every pair over, everywhere.** Each circle, page and arc keeps its own two colors and only changes them round: the pink circle with dark red words becomes dark red with pink words. Tapped at the top of Home in the web app, one circle took another color and one stayed as it was, since the arc under his smile was not turned with them (setLight in js/circle.js). The arc at the bottom now follows the same rule in every palette (arcPair, arc_hides in esp32/main/ui.c).
- **A coin's colors turn over too**, on its circle, on its address and in the swap tray: orange with white becomes white with orange. They stayed as they were before. Only a page with a full-size code of a key or a payment stays dark on light both ways, for the camera that reads it.
- **He also says "You can always swipe up from below to go back"**, once, right after "Tap my smile to go back" on the first screen that is opened (shared/guide.js swipe).

## v1.1.513 (2026-12-28)

- **A name on two rows under Invert colors** keeps clear of its circle, in the languages where it is that long.

## v1.1.512 (2026-12-28)

- **The install page's circles fit their words** in every language: a word that is too long for its circle is a little smaller, where it was cut off before.

## v1.1.511 (2026-12-28)

- **The web app in eleven languages**, and its install page too: English, Spanish, Portuguese, French, German, Russian, Hebrew, Arabic, Hindi, Chinese and Japanese. It opens in the language of the browser. Settings > Language changes it, on the same carousel as everywhere; before there is a wallet, a small globe in the corner leads there too, for whoever can't read the circles. The pick is kept in that browser.
- **The wallet's words are never translated.** Poems, phrases, seed words, addresses, amounts and codes are the same in every language and stand from left to right. The same words open the same wallet, whatever the language: every coin's first address was compared in eight of them.
- **With a wallet open it asks before it changes**, because the page opens again and the wallet closes with it.
- **Names in circles and under signs** are measured in the language they are drawn in, so a longer one takes two rows or is a little smaller. Hebrew and Arabic run from right to left; circles, his face, coins and codes stay where they are.
- The languages are the same shared part as on aftpeople.net, hiu.sh and any.network: `lang/lang.js`, and one list of sentences for each language. `node tools/lang.mjs` checks that none is missing. A sentence that isn't in a list shows in English.
- Only the web app changes. Jonemo itself, big and small, stays at 1.1.510 and in English.

## v1.1.510 (2026-12-28)

- **Simulator** (Extras > Advanced), in the web app and on both Jonemos: every setting of how the circles move and lie, tried on the circles of its own page as they are set. Gravity, Bounce, Glide, Attraction and Pull reach toss them up, so that each change is seen; Gap, Size, Edge size, Edge depth and Edge gap put them where they lie now. On a wide window all ten stand on the left, beside the round screen; elsewhere one at a time stands over the circles, and a swipe on its name brings the next. Defaults sets all of them back.
- **New settings**, for every screen: Attraction (the circles inside draw each other) and from how far, how far apart any two lie, how big the ones inside are, and how far in the ones at the edge come. All start as it was. Where there is no room for so wide a gap, a screen takes as much of it as fits.
- **Interaction, Edge circles and Sliders** are gone from Advanced: the Simulator has it all, and what was set there stays.
- **The small Jonemo's circles fall into place** on nearly every screen, as on the big one. Before, they were just there. The way they fall is worked out when the program is made (esp32/tests/host/render11/falls_new.sh).

## v1.1.509 (2026-12-28)

- **More than one wallet on Jonemo**, big and small, as in the web app: Settings > Security > Add another wallet, by the same two ways in as on Home. With two or more, that circle is Wallets: a tap on one opens it, and the one that is open says so. Addresses has its name under the title then. Nothing else shows with only one.
- **The seed that was kept before is Wallet 1.** Every new one goes to a free place of its own, up to six, and is written before anything else changes, so none is ever written over. The wallet that is open stays open until the other one is there.
- **Delete the seed** deletes the open wallet, names it when there are more, and opens the next. The others are not touched, not even for a moment: what is deleted is written over with zeros where it lies in the flash, older copies too, and read back to be sure. Before, the whole area was erased and the settings were written back.
- **Factory reset with the seed kept** erases only the settings now; the seeds stay where they are.
- **Forget on restart** holds for all of them, and Jonemo doesn't update by itself while a wallet is open that isn't kept.

## v1.1.508 (2026-12-28)

- **The swap tray on both Jonemos is the web app's now** (Extras > Swap tray). The people's ring turns and the tray inside it carries the coins; every spin asks first, and who got what stands there until Done. The numbers of slots and clicks are carousels at the two sides, right on the tray, and it changes under them. "Any" goes round five to ten times, and a swipe by its own speed, but chance alone says where it stops.
- **Everyone on it is a marble**, with the same fall, bounce and throw as on every other page: they lie at the edge of the tray, go where they are thrown, and out when dropped or thrown into the circle above.
- **The question mark** shows four short pages on how it works, with Jonemo's hand; the first time they come by themselves.
- **Swap trays** says under each name how many slots and people it has, and one dropped into the circle above is deleted. Coin and Amount go round and round, the coins with their logos.
- All the sizes, times and words come from the shared lists, and the rules were compared with the web app's: the same amounts, times and stops. The coins stay samples: nothing real moves.

## v1.1.507 (2026-12-28)

- **The small Jonemo is level with the web app and the big one**, and from this version on it takes new versions over Wi-Fi. This one still has to come over the cable once, at jonemo.com/install; a kept wallet and the settings stay.
- **How it does that with 4 MB**: there is no room for two whole versions side by side, so it holds a second, small program that only updates (esp32/updater). The main one has no Wi-Fi in it at all: it restarts into the updater, which looks, loads the signed version in place of the old one, checks it and starts it. If the power goes halfway, the updater starts again by itself and finishes. It never touches the kept wallet. By itself it looks only while the screen is dark, and the screen stays dark.
- What the small one still doesn't have, because of its parts: anything that needs a microphone, earphones or an SD card (signing by sound, Sing, iPod, the voice recorder), and what needs more memory than it has (Create avatar, Dome and Shading, and his show as the screensaver).
- **Extras on the big Jonemo** had more circles than fit since 1.1.505: About was missing, and the page had the name of the one before. Where many circles share a page the smallest get a little smaller now, down to what their names need, on Jonemo and in the web app.
- The check before each release opens every page under Settings again, on both devices.

## v1.1.506 (2026-12-28)

- **Home smiles again, on the arc.** The bottom arc is back on Home with Jonemo's smile on it, so that the whole screen smiles. When Home opens, his mouth starts close under his eyes and slides down onto the arc as the arc comes up. It is one mouth all the way: its size, bend and line change little by little, and its color changes where it crosses onto the arc.
- **The same on the way back from the screensaver**: his mouth of the show becomes the small one and slides down to its place.
- **His finger points beside the smile**, so that the smile and the chevron above it stay in view.
- A rule in the style sheet: an arc never comes without the smile (shared/styles.js bottom_arc). The same in the web app and on Jonemo.

## v1.1.505 (2026-12-28)

- **Factory reset says it all in view.** Before anything is deleted, two or three short lines say what goes and what stays, and nothing speaks or folds over them. The circles there hold their whole names.
- **A circle is always big enough for its words**, on Jonemo and in the web app: every row of a name stays clear of the edge, and a circle with a name is never tiny. Every screen is checked for it before each release.
- **Every code says what to scan it with.** One for the web app names the circle to press there, such as Scan watch key; one for the phone says to use its camera. If the web app is shown the code of Jonemo's own Wi-Fi, it says so.
- **One wave everywhere**: while Jonemo listens, in the Sound test, when a microphone is picked, and in the voice recorder. It is taller, and the loudest sound of the last moments fills it, so a whisper moves it as well as a shout (shared/styles.js wave).
- **Checking a transaction**: what is wrong with it comes first, and the amount, the fee and the whole address are in view without scrolling.
- **The web app has no square pop-ups left.** Forgetting a watch key asks on one page of the circle and no longer a second time in a square one. A new version that would close an open wallet is said by the number in the corner, and a tap on it asks. The old Classic view and all its pop-ups are gone, which makes the page about 75 KB smaller.

## v1.1.504 (2026-12-28)

- **Swiping between addresses follows the finger.** The next code stands right beside the one in front and is seen from the first bit of a swipe on, from either side and from above and below. Before, both faded on the way, and the next one was invisible until the finger had come a third of the way. Let go, the page goes on from where it is at the finger's own speed and comes to rest; a short quick flick shows the next one coming in all the way, several quick ones each count, and one let go too early glides back. The same between two coins at the top. The directions are as they were (shared/styles.js leaf, js/carousel.js, esp32/main/carousel.c).
- On Jonemo the two addresses on either side are drawn ahead, and only the part of the glass that moves is sent.
- Slow swipes, quick flicks and swipes let go early are now part of the checks before each release, in the web app and on Jonemo.

## v1.1.503 (2026-12-28)

- **Fixed: Create avatar slowed Jonemo down and could restart it.** With every new person or new hair, his hair, scarf, cape and skirt are hung sixty times over in one picture, and each round made hundreds of small lists: several megabytes at once, more than the device had free. The same rounds now make none, and he moves exactly as before (js/avatar-body.js). Drawing his body makes far fewer too, so every picture takes less than half the memory it did (js/avatar-draw.js).
- **It can no longer restart Jonemo**: if the memory should ever run out on that page, the page starts over by itself with the avatar kept (esp32/main/js/jsrt.cpp, jspage.cpp). Minutes of wild play, and memory running out at any point, are now part of the checks before each release.

## v1.1.502 (2026-12-28)

- **Screensaver on Jonemo**: with the bulb off, the carousel of Settings > Screensaver stands under it with the seconds until the light dims, and changes that setting (Dim screen). The line says "Keeping the lights on" or "Dimming in 30 seconds", with the number that is in front. Screen off stays later than that. A small sun marks the low end of the brightness arc (esp32/main/ask.c, ui.c).
- **The badge on his cap is the tiny Home** of the Invert colors sign, in the cap's own two colors, in his show, on his face and in Create avatar.
- **His hand points at every circle he names on Home**, also at one that lies high, like Addresses with a kept wallet, where it stayed away before. It keeps clear of his smile (shared/guide.js hand).
- **Sign a transaction**, where it said payment, through the whole of it: in the app, create the transaction, then tap Play to Jonemo, then tap Listen.
- **The wave on the listening screens is larger and far more sensitive**: a quiet room already moves it, louder sounds more (esp32/main/audio_rx.cpp).

## v1.1.501 (2026-12-28)

- **A real smile**: on Home it is his mouth, wide under his eyes, where it lay flat along the bottom edge before. The same curve, smaller, lies on the bottom arc of every other screen, a little lower than before. A tap on the smile itself opens Settings too, and he speaks with it as the guide; with his bow tie on it is small. One drawing for the web app and both devices (shared/styles.js home_smile).
- **A swipe up is shown by a wide chevron** as wide as the smile, which goes up a little and back, in place of the ring that rose from it.
- **Update screen on Jonemo**: it says "New update", "Version" with its number, and under it the one you have. The number was missing when the update started by itself: the page was made before the number was known, and never looked again. Under the percent stand how much is here and how long the rest takes, from a slow average: tens of seconds, from a minute on whole minutes. After the countdown it says "Restarting", with three dots that come one by one, while it checks the new version and starts again (esp32/main/ui.c, newer.c).

## v1.1.500 (2026-12-28)

- **The web app has no lights and no brightness**: the phone has its own. A touch during the screensaver shows only how to wake him, "Swipe up to wake", and he goes on right above it. Nothing in the web app dims, and during the show the phone goes by its own time (js/circle-wake.js).
- **The sign of Invert colors is easier to see**: the tiny Home is larger, its bottom arc too, and the same thin line stands round it on every page. Extras > Advanced > Icon as now shows it as Home looks now, instead of after the tap.
- A name that was never declared is fixed in the picture of an address card (index.html). Every script is checked for such names before a release.

## v1.1.499 (2026-12-28)

- **Fixed: holding the sign at the top of Home stopped the web app** with an error (js/circle-quick.js): a semicolon stood where the list of names needs a comma.

## v1.1.498 (2026-12-28)

- **The sign of Invert colors is a tiny Home**: the round screen in the color that a tap gives it, with the real bottom arc in the color it has now, and a thin line round it in the ink of the page. It was a circle cut in two by an upright line. In every scheme, in Settings and in the menu at Home's top (shared/styles.js mode_icon).
- **In a frame on another page the version number is hidden**; on jonemo.com it stays in the corner (css/circle.css).

## v1.1.497 (2026-12-28)

Ethereum in its own blue, and a new person at a tap.

- **A coin's color scheme and its circle on Colors read one value**, the coin's own pair in shared/styles.js coin_colours, so the two can't differ. Ethereum opens in the blue and white of its coin, where it was gray, and its other six pairs are blues, a violet and a slate that go with it, from palettes on media.io. A Jonemo that has the gray one takes the blue one by itself.
- **Create avatar has Random**: a tap makes a whole new person. All of him shows first, waving, and then the picture goes in on his face.
- The counter's code (install-counter/) is at its version 7.

## v1.1.496 (2026-12-28)

Seven pairs of colors, one hand, and a screensaver that a touch no longer ends.

- **Every color scheme is seven numbered pairs, a dark one and a light one.** Number 1 is the scheme's own: Bitcoin opens orange with a white smile, Ethereum gray with white. The circles take the pairs in order, and Invert colors turns every pair round. The ones that a coin's logo doesn't give come from palettes on media.io.
- **A circle has the same color on the web and on the big Jonemo.** The menus Create a wallet, Any text, Word count, I have a wallet and the ways to make a seed are in shared/menu.js now, and a circle that only one of them shows keeps its place in the count.
- **Small writing on a color that is hard to read on gets a deeper tone of it.**
- **One round hand in the whole screensaver**, for holding, pointing and waving.
- **A touch during the screensaver** brings a bulb, a brightness slider and "Swipe up to wake", and he goes on beside them, smaller. The bulb keeps the lights on or lets them go out, and says so for a moment. A swipe up from the bottom wakes him.
- **Inside another site's page only the round screen is drawn**, and that page shows around it.
- Invert colors stands on the line with the other signs in the menu that is held open.

## v1.1.495 (2026-12-28)

The update screen of the big Jonemo, in full in esp32/CHANGELOG.md. The web app itself is as it was.

- **A new version for a Jonemo is only shown once it is signed.** It waits in esp32/release/next-big.json, and the workflow that signs it makes it latest-big.json. Before, there was half a minute, and up to five with GitHub's cache, in which a Jonemo found it unsigned and refused it.

## v1.1.494 (2026-12-28)

The colors of 1.1.480 are back.

- **The circles take light and dark in turn again**, and so do the pages they open. Since 1.1.481 most of them had the dark one of their two colors.
- **A sign or a switch no longer takes a color from the circles beside it.**
- **The whites of his eyes are white, or almost**, whatever the palette: one rule, in shared/styles.js face.white.
- **Colors**: Nord, Catppuccin, Solarized and Dracula are back beside Jonemo and the coins. Random puts on another scheme with every tap, one of twenty from coolors.co in another order. Make your own is every color of the palette, to change one by one.
- Make a palette is gone: Random does it in one tap.

## v1.1.493 (2026-12-28)

A circle opens a screen of Jonemo's own, which you come back from. What acts where you are is a sign, a switch or a choice.

- **Colors**: Make a palette and My colors are back there. A palette named after a coin looks as that coin does, its colors and logo and no name, and the one that is on is bigger than the rest.
- **The screensaver has the colors of the page it comes over again.**
- **These were circles and are signs with a name now**: Another poem, New words, Another palette, Add and Take away in My colors, Another order and Type my own for a hidden wallet, Download and Copy on the pages to read, Start again in Word list practice, Play to Jonemo, Play and Save on a recording, and See it online.
- **All of it**, on the Send screen, and **Type live**, in the Sound test, are switches.
- The signs are one list, shared/styles.js sign_icons, for the web app and the devices. A test walks every screen and presses every circle.

## v1.1.492 (2026-12-28)

Fewer settings.

- **Settings has only what people use**: Flat look, Invert colors and Guide as switches, then Colors, Sound, Security and Extras, and Add to Home Screen where it can be done.
- **Colors opens the ready-made palettes at once.** Make a palette and My colors are in Extras > Advanced.
- **Face is in Extras**, beside Create avatar.
- **Extras > Advanced** also has Capitals, Left hand, Double-tap zoom and Screensaver now. Every setting keeps the value it had.
- Security, wallets, words, passphrase and reset are where they were.

## v1.1.491 (2026-12-28)

On the big Jonemo a new version downloads at once. In full in esp32/CHANGELOG.md. The web app itself is as it was.

## v1.1.490 (2026-12-28)

New versions announce themselves on the big Jonemo, and circles and signs are there too.

- **On the big Jonemo**: the three update screens, signs and switches that act at once, Settings > Extras > Advanced, and a clock kept in UTC. In full in esp32/CHANGELOG.md.
- **The install page counts an install once the new version runs**, no longer when it is only written. It waits for the device to say its version; one that says another version, nothing, or that starts again and again isn't counted.
- **The guide leaves Settings**: with signs at the top it stood in front of them. It is on every other page it was on.
- The change log opens on GitHub. All times in the code are in UTC.
- Old preview pages: lines that no browser reads are gone.

## v1.1.489 (2026-12-28)

A circle opens a screen, a sign does its one thing. In the web app.

- **What acts at once is no circle any more.** Guide, Invert colors, Capitals, Flat look, Left hand and Double-tap zoom are signs and switches, in rows under the page's name. They give way under a finger and spring back. Copy and Share beside an address, Copy under the watch key and Invert in the quick button are signs too.
- **The circles that open a screen fall and collect at the bottom**, and never cover a sign. A swipe up is Back also when it starts on a sign.
- **Settings is shorter.** What was there to try things out is in Settings > Extras > Advanced: Edge circles, Dome, Size on screen, Shading, Interaction and Sliders. Each keeps the value it had. Flat look stays in Display: on is flat, off is the dome.
- Two names say what the switch is for: Letters is now Capitals, and Held in is Left hand.
- Two fingers still zoom everywhere, and a double tap brings the normal size back.
- shared/menu.js says of each item whether it opens a screen or acts, for this app and the devices.

## v1.1.488 (2026-12-28)

Round cheeks, and the avatar maker on the big Jonemo.

- **Create a wallet and I have a wallet are his cheeks**: two smaller, rounder circles that stand nearly whole on the screen, below his eyes and beside his smile. So are Your wallet and Addresses with a wallet open. They look like this whatever size Edge circles was set to; the slider still makes them a little bigger or smaller.
- **The big Jonemo has a new version**, 1.1.488, with Extras > Create avatar. It runs this app's own page, line for line: esp32/tools/js2cpp.mjs turns its script into a program for the device when a version is made. All of it is listed in esp32/CHANGELOG.md.

## v1.1.487 (2026-12-28)

Switching wallets is a setting. In the web app.

- **Home and Your wallet look the same with one wallet or several.** The faces, the swipe and the More circle are gone from Your wallet. Only the name at its top is the name of the wallet that is open, so nobody sends from the wrong one.
- **Settings > Security has one circle for all of it.** With one wallet it is Add another wallet, as before. With two or more it is Wallets: tap one to open it, tap the open one to change its name, and the last circle adds another.
- Remove is where it was, in Your wallet, asks by name, and takes away only the wallet that is open.

## v1.1.486 (2026-12-28)

Cheeks beside his smile. In the web app.

- **On Home the two circles at the sides are his cheeks**: a little higher up and a little smaller, beside his eyes and his smile. So they are with a wallet open too. The sliders of Edge circles make them bigger or smaller as before, and a size you had picked stays.

## v1.1.485 (2026-12-28)

The big Jonemo catches up with the web app, and jonemo.com/install counts.

- **The big Jonemo has a new version**, 1.1.485: the first screen's story, his smile as the way back, the drawn hand that points, the quick button, the sliders for the edge circles, left hand, the palettes and the curve of the circles, and his mime. All of it is listed in esp32/CHANGELOG.md.
- **jonemo.com/install counts each install that worked**: only the version, and the big or the small Jonemo. Nothing about who installed it. The page says so. If the counter can't be reached, the install goes on as before. What the counter keeps can be read in install-counter/.
- The notes in the code and in both change logs are tidied up. Only notes and texts changed; the code is the same.

## v1.1.484 (2026-12-28)

More than one wallet, for those who want it. In the web app.

- **One wallet is still the usual way.** With a wallet open, nothing on the main screens offers another one.
- **Settings > Security > Add another wallet** is where a second one goes in, made or typed, in the same two ways as the first. The one you have stays open. If you come back without a new one, all is as it was.
- **Your wallet with two or more** has a face, a name and a color for each. Swipe sideways in the upper half, or tap a face, to go to another. A tap on the big face gives that wallet another face, and More has its name to change. None of it is made from the words.
- **Remove takes away only the wallet that shows.** With one left, Your wallet is as it always was.
- **Each keeps its own passphrase and hidden order.** The phrases are kept as before: only on the open page, and gone when it is closed.

## v1.1.483 (2026-12-28)

The circle drops in like a ball, the Swap tray is new, and he can mime. In the web app.

- **The circle drops in.** It falls from above, lands on the bar under it and bounces until both are still, so you see that the bar is what moves it up and down. A tap puts it down at once. The bar stands lower now, away from where you swipe.
- **Swap tray** is its name everywhere, and it works right on the tray: swipe up or down on the numbers at the sides for slots and clicks, up to 100 slots. Any number of clicks is really any number, 5 to 10 for each slot, and it runs out in one go.
- **Swipe the tray round.** The harder, the faster, and more swipes make it faster still. Chance alone decides where it stops. The people go round now and the coins stay; push the inside and the coins go round.
- **People move like the marbles** on the tray: they fall, bounce, push each other and can be thrown. It asks before every spin, and what everybody got stays until you tap Done.
- **Coins are picked by their logos**, with amounts from 1 to 1,000 times the smallest. Drag a tray up to delete it. A ? shows in four short steps how it works. Everything on it is still a sample.
- **He mimes.** In his show he feels his way along a wall that nobody sees, and pushes it. And when he sets his bow tie straight, it goes where his hands go.
- **The screensaver has Home's colors**, dark or light, whatever screen it starts on. After a few seconds the bulb and its message come up near the top: the light stays on in the web app, and a tap anywhere goes back.
- **Settings > Display > Held in**: right hand or left hand. For a left hand the circles stand the other way round.
- **Settings > Colors > Shading > Curve**: circles that come out, that go in, or mixed, where the light ones come out and the dark ones go in.

## v1.1.482 (2026-12-28)

Sliders, and a quick button at the top. In the web app.

- **Edge circles has two sliders now**, with circles round them that change as you slide. Size makes the circles at the edge smaller or bigger, and Gap lets them stand apart. A size you had picked stays.
- **Extras > Sliders** is a page to try what feels right on a round screen: one to six sliders that go up and down, one to six that go sideways, or one on each side. The one at the top says how many, and a tap on the words goes on to the next kind. A finger near a slider moves it, and it doesn't have to catch the knob.
- **A quick button at the top of Home.** For a few seconds a sign with a message stands there: tap it to invert the colors, or hold it for more. Held, a circle comes down from the top with Palettes, Invert and Edge circles on it. Left alone, it goes away. A tap at the top of Home brings it back at any time.

## v1.1.481 (2026-12-28)

The circles move as real things do, his smile is the way back, and the palettes are named after coins. In the web app.

- **Circles on a wheel.** When you open a screen, its circle comes over the one you were on, from the place where you saw it. The one you were on goes up and away over the top, behind, and comes back from below, where it waits at the bottom. Going back is the same move again, on every screen, with a swipe up or a tap.
- **His smile is the way back.** At the bottom of every screen his smile lies on the circle you came from, in place of that screen's name. It opens and goes along under your finger. Colors has its own name on it now.
- **Colors that stay.** A screen's circles always have the same colors. Most of them are dark, and the one to begin with is light. With Invert colors it is the other way round.
- **Invert colors** is the new name of Dark mode, with the half circle that turns as its sign.
- **Seven palettes, named after coins:** Jonemo, Bitcoin, Ethereum, Solana, Litecoin, Dogecoin and Stellar. A palette's circle has the color that you get. Each has a dark base color and a light one, and seven or eight more colors, each with a dark partner of its own. They come from well-known open color schemes. The white of his eyes is the light base color, never green.
- The small circles in Colors and in Make one show both colors of each pair, half and half.
- **His pointing hand is the round fist** now, number 4 of the six.
- **Create avatar has hands**: 15 kinds, with sizes and colors. An avatar you already have stays the same.
- Create a wallet and I have a wallet are pink and dark red, so that neither is taken for his smile.

## v1.1.480 (2026-12-28)

Jonemo comes in by himself, his smile is the button, and you can make an avatar. In the web app.

- **A new start.** The balls gather and turn into his two eyes, a smile comes in under them, and then the two circles come out from behind him to the sides. His eyes stay in the middle while he tells you what to tap: a circle to create a wallet, or the other one if you already have a wallet. A tap skips to the end.
- **His smile is the way to the rest.** When he has told you about the circles, his smile goes down to the bottom, and a small ring shows the swipe up from it. Touch the smile and it opens wide into the button for Settings. Settings has the color of the smile now.
- **A new pointing hand**, drawn with one thin line. It comes from under his eyes and points up at what he talks about.
- **Extras > Create avatar.** Swipe left or right for another style, and up or down for another part: hair, eyes, nose, hat, shirt, shoes and more, 18 parts in all. The words at the bottom change its size, length or color. The first stop, Somebody new, makes up a person at every swipe, and the last one, Moves, has him dance, jump and do kung fu. Hold him and you can throw him. Your avatar stays on this phone, as you left it.
- Scan watch key is in I have a wallet now, and no longer on the first screen.
- No ear buds and no ears in his show, only the big headphones. Display > Face brings the ears back.
- Where a new version is offered, here and on jonemo.com/install, it says which one you have and which one you can get.
- In the games, "Long press to leave" can be read on the iPod too, and it stays while Sing asks for the microphone. Sing shows its points from the first gate on.
- On the pages with buttons of their own low in the circle, a tap down there works again; a swipe up there is still Back.

## v1.1.479 (2026-12-28)

The circle goes where your thumb is, and a swipe up always takes you back. In the web app.

- **A bar under the circle** moves it lower or higher. Pull it, and the circle goes along and stays where you let go. A tap on the bar takes the circle all the way down, and the next tap back to the middle. It is there again the next time you open the app.
- **The web app never dims or darkens the screen.** It also asks the phone to keep the screen lit while the app is in front, where the browser can do that. The two times for dimming and screen off are gone from Settings > Screensaver on the web. A touch ends the screensaver at once.
- **Swipe up from the bottom to go back, on every screen**, also from an open address. It works from the whole lower part of the circle and not only from the bottom button, also when the swipe is slanted, short or slow.
- The four arrows in the bottom button are gone. On an address, swipe left or right over the code for the next address, and up or down over it for the next coin. A long poem scrolls when you swipe on the poem.
- **With a wallet open, Home shows Your wallet and Addresses.** Create a wallet and I have a wallet come back when you remove the wallet.
- **Coins fall on the other coins.** One that you throw no longer slides through the rest to its old place. When a coin comes to rest on the name of the screen, the name moves to where there is room for it.

## v1.1.478 (2026-12-27)

A small smile, a hand that points, the line stories, and videos to send.

- **His smile on Home** is one short line along the circle now, small and gentle, in the color of his eyes. Tap it, slide up on it or push it sideways for Settings, as before.
- **He points.** When he tells you about a circle, his hand comes out, points at it and taps: "Tap here to create a wallet." He starts with the circle that gets you going, and ends with his smile, for Settings. So he does on every screen where he names the circles.
- **Extras > Line stories**, on the web, the big Jonemo and the small one. A fellow who is one unbroken line acts out a poem that is made up on the spot, a new one every time. Tap for another story. A long press leaves.
- **Display > Face** has two more boxes: Show: ears, and Show: phones. They say whether his ears, with the ear buds in, and his headphones come into his show. Both are on to start with.
- **Extras > Make a video**, in the web app: Jonemo makes a video of himself, to send to someone, with no screen recording. His show is the whole of it, from the opening to the dark, and a touch wakes him up. His dance is short. What I do films what you do, up to 3 minutes, with a light spot where your finger is.
- The video is a square MP4 with no sound. It is made on your phone and sent nowhere until you press Share or Save. Your words, keys and addresses are never in it: the Jonemo that is filmed is a second, empty one that can't reach anything the app keeps.
- Fixed: a change on the Face page was not read aloud, and not kept together with the others.

## v1.1.476 (2026-12-27)

He smiles at the bottom of Home, and nothing on the opening frowns any more.

- **Home**: the word Settings and its arc are gone from the bottom. His smile is there, in the color of his eyes. Tap it, slide up on it, or push it sideways: it opens wider and goes along with your finger, and Settings comes up from under it. The round top of the old arc had looked like a mouth turned down.
- When he speaks on Home he speaks with that smile, and it hops when he tells you about Settings.
- His mouth has the color of his eyes everywhere, and one shape everywhere. It sits lower, and so does the bow tie.
- **The show starts with the light on.** The bulb fades in once, with what a tap does, and fades away: tap the bulb for light on or off, tap elsewhere to go back. He no longer begins with a frown.
- **An address**: swipe left or right anywhere over the code for the next address, just as on the numbers under it. Up and down still work.
- Fixed: his hat broke the shading at the top of the circle.

## v1.1.475 (2026-12-26)

The swap wheel and the voice recorder are in the web app.

- **Extras > Swap wheel**, on the web, the big Jonemo and the small one. Sample coins only: nothing real moves.
- Everyone sits at a slot round the wheel, and what each slot puts in lies on the tray inside. Press Spin and the tray turns: everyone gets what lands before them. Several people in one slot split it equally.
- Drag people from slot to slot, or up to the edge to take them out. People, at the top, adds them. 2 to 100 slots.
- It moves one click, as many as you choose, or any number. Or push the tray with a finger and see where it lands.
- Tap a slot to choose its coin and how much. There can be six wheels.
- **Extras > Voice recorder**, as on the big Jonemo: the same pages, words, colors and wave. The browser asks for the microphone when you press Record, and never before; it is let go the moment the recording stops. Back, a swipe, locking the phone or going to another page stops it and keeps what was said.
- Recordings stay on this phone, in the browser, and are never sent anywhere. Save file gives one out as a WAV, the same kind as on Jonemo's card. Delete asks first. Factory reset takes them too, and says how many.

## v1.1.474 (2026-12-26)

Game, Sing and iPod are in the web app too, in Settings > Extras, as on Jonemo: the same pages, words, colors and numbers.

- **Game:** push the balls with a finger, tap an empty spot to add one, tap a ball to take it away; 40 at most.
- **Sing:** hum high to rise and low to sink, through the gates. The microphone is asked for when you open Sing and is off again when you leave; nothing is kept or sent. If it isn't allowed, the page says so, and a tap asks again.
- **iPod:** a finger round the wheel runs through the lists, the middle opens, MENU goes back. As on Jonemo it is only menus: nothing plays.
- A long press leaves all three, back to Extras, and a line says so when you come in.
- The big Jonemo has a voice recorder now; the web app's comes next.

## v1.1.473 (2026-12-26)

The web app and both Jonemos have the same Settings now.

- **Security:** Factory reset, Why it is safe, Phrase or seed?, Verify it and Offline copy are in it. Jonemo's Security has the two pages to read too.
- **Extras:** Word list practice, About and Classic view.
- **Word list practice is new here.** Type a word, or the start of one, and see what is on the list; with 12 words or more it says whether they'd make a seed. Nothing you type there is kept.
- Sound opens the Sound test, in the place Sound has on Jonemo.
- Fixed: on the pages to read, the name of the page stood on top of the dots.

## v1.1.472 (2026-12-26)

For the big Jonemo: joining your Wi-Fi is easier when the password was wrong. More in esp32/CHANGELOG.md. In the web app only two settings that nothing used any more are gone.

## v1.1.471 (2026-12-26)

He stretches the way people do.

- When he wakes up after a long time in the dark and yawns, his arms come up from below, go straight out to his sides, 25 degrees up, tremble there for a second and drop. Before, two fists went straight up.
- He has arms for this, drawn with the same line as his hands, and only while he stretches.
- The same in the web app and on both Jonemos. A touch still wakes him at once.
- **The screensaver's times**: it starts 20 seconds after the last touch, the screen dims at 30 and goes dark at 40, also in the middle of his show (until now only after a whole one; the bulb keeps the lights on to the end); with a QR code on it none of that before 50. A time you set yourself stays. The same in the web app and on both Jonemos, from one list; until now the web app didn't dim or go dark by itself.

## v1.1.470 (2026-12-26)

He wakes up in the web app too, as on Jonemo.

- When the screen has gone dark during his show, a touch on Home wakes him up: his eyes open one after the other. After a minute or more in the dark he is tired, and yawns and stretches first. Another touch and he is awake at once.
- The code of the old screensaver, the bouncing circles, is gone. Nothing else looks or moves differently.
- The big and the small Jonemo stay on 1.1.469.

## v1.1.469 (2026-12-26)

The big Jonemo updates itself over Wi-Fi: join your Wi-Fi once under Settings > Update software, and new versions come while it rests. More in esp32/CHANGELOG.md. The web app itself is as in 1.1.468.

## v1.1.468 (2026-12-26)

Pick any color from a globe, in the web app and on both Jonemos.

- **Color globe.** Settings > Colors > My colors: tap the big color and it opens into a globe of all colors. Turn it with a finger, flick it, or tap a color to bring it to the middle. The bar at the right goes from vivid to gray. The page has your color all the while, and Back keeps it. It takes the place of the ring of 26 colors.
- **Shading.** Settings > Colors > Shading: how strong the light side, the dark side and the fade of the page are, 0 to 150 %. 100 is as it was, and stays the start.
- **Palettes.** With one color of a palette changed, every other page and circle keeps its own.

## v1.1.467 (2026-12-26)

The web app and both Jonemos, the big and the small one, at one number and from one code.

- **Home.** The bottom arc says Home in letters, in place of the bent bar.
- **Headphones.** In the screensaver he takes his ear buds out before he puts the headphones on, never both.
- **Balls.** They bounce off what is really there: his eyes, his brows, his hair, the cap or the headphones' band.
- **Shading.** The glass's shading lies over him and the balls. With the flat look there is none.
- **Signing page.** The page that makes the key for the software has the base colors only.
- **On Jonemo.** Wi-Fi had too little memory to start; it has enough now, and says why if it ever fails. More in esp32/CHANGELOG.md.

## v1.1.466 (2026-12-26)

A new file for the small Jonemo, on jonemo.com/install. Rotation: what was 270 is now 0, so it stands the right way up from the start, and the circles fall down on the glass.

## v1.1.465 (2026-12-26)

jonemo.com/install now really looks for a newer version every 5 seconds, and shows the newest one for the big and the small Jonemo: its own safety rule had kept it from reading that. It takes the files from jonemo.com itself, so a new one is there at once.

## v1.1.464 (2026-12-26)

The small Jonemo's file has its sum beside it, which GitHub asks for before it signs.

## v1.1.463 (2026-12-26)

The small Jonemo has its first file: jonemo.com/install puts it on, the same way as on the big one.

- **The same button.** Plug it in and press Install: the page sees that it's the small one and takes its file.
- **Version numbers.** The page's own version stands in the bottom right corner, and under the circle the newest version for the big and the small Jonemo.

## v1.1.462 (2026-12-26)

jonemo.com/install doesn't get stuck any more, shows how far it is, and wears the base blue and light blue only.

- **Never a silent wait.** Each step has its own time limit. When one runs out the page starts over once by itself, and then says what to do. Before, reading what runs on him could stand still for minutes: the page asked its next question while his last answer was still on its way.
- **How far it is.** One bar from the first second to the end, with the step it is at in words.
- **He starts again by himself.** The page really presses reset at the end now. When he stays in install mode after a start with BOOT held, his own watchdog restarts him, and if that can't be seen to work, the page says to unplug him and plug him in again.
- **It keeps itself new.** It looks for a newer version every 5 seconds and refreshes by itself, never during an install or over a message.
- **What happened** has a Copy button.

## v1.1.461 (2026-12-26)

jonemo.com/install leaves Jonemo alone until you press Install. Before, opening or refreshing the page looked at what runs on him, and that stopped him.

## v1.1.460 (2026-12-26)

Settings has a circle that puts Jonemo on your home screen, with his face as the icon.

- **Add to Home Screen.** In Chrome and Edge one tap asks and adds it. On an iPhone, an iPad and in other Android browsers it shows the three or four taps it takes, with the signs as they look there: in Safari, in Chrome for iPhone, and where only Safari can do it.
- **Out of the way.** The circle isn't there once Jonemo runs from the home screen, nor in a browser that can't do it.

## v1.1.459 (2026-12-26)

On jonemo.com/install nothing stands on top of anything any more: the picture of the board and the steps with the BOOT button have their own room above the round buttons.

## v1.1.458 (2026-12-26)

It's Jonemo everywhere now, and jonemo.com/install puts the software on it.

- **The name.** No more "puck" on the screens, in the app, on the pages and in the names of the files. Where it matters which one: the big Jonemo and the small Jonemo.
- **jonemo.com/install.** Plug it in, press Install and pick it: the page sees which Jonemo it is, takes the newest file for it, checks that the file is whole and signed with your key, and puts it on. After that first time, opening the page and plugging it in is enough. A wallet and the settings kept on it stay. It works in Chrome and Edge on a computer.
- **Signed for one board.** Each file's signature says which Jonemo it is for, so neither can take the other's.

## v1.1.457 (2026-12-26)

Your signing key is in, and the signing page looks like Jonemo.

- **Signed.** The public half of your key is in the puck's software now (core/release_key.h), so GitHub signs each version by itself with the private half that only it and you have. A puck will take a version over Wi-Fi only with that signature.
- **The signing page.** Him in place of the two plain eyes, and one circle for each step, in the app's colors.

## v1.1.456 (2026-12-26)

The signing page speaks of your Jonemo software, and works as a file too: saved, and opened with no internet.

- **Its words.** "The key that signs your Jonemo software", there and in GitHub's own step. The secret keeps its name, so a key made before this works as it is.
- **One file.** The page is all in one file and loads nothing. A copy opened from the disk makes the key and copies it just the same, also in a browser that gives such a page only the older way to copy.

## v1.1.455 (2026-12-26)

The words on the buttons of the signing page are as large as the rest of it.

## v1.1.454 (2026-12-26)

Getting ready for a puck that updates itself: its versions will be signed.

- **A page that makes the signing key**, at jonemo.com/esp32/sign: it makes the pair in the browser and has no connection of its own. The private key goes into this repository's secrets, by hand; only the public one goes into the puck.
- **Every puck version on main is signed by GitHub** from then on: .github/workflows/sign-puck.yml with esp32/tools/sign-release.mjs. It runs only for main, uses nobody else's actions, never shows the key, and signs only a file that is whole and the one its notes name. Until there is a public key in esp32/core/release_key.h it does nothing.
- The app and the puck's file are as they were.

## v1.1.453 (2026-12-26)

The app is called Jonemo now, and he is its icon.

- **The icon**: Jonemo with his windblown hair, the same him as in the picture of a shared link, in place of the one with the bowler hat. It is drawn with the app's own face. A phone that has the app on its home screen shows the new icon once it is added again.
- **The name** under the icon, in the browser's tab and in About is Jonemo, in place of "Phrase to seed".
- The puck's file stays 1.1.452.

## v1.1.452 (2026-12-26)

A pad with four arrows in the bottom arc, which grows under a finger, on the web app and the puck alike.

- **The pad**: where a screen has something to move, the arc has an arrow for every way there is, drawn from the arc's own shape, with the page's name in the middle. It takes the place of the metal wheel. On an open coin left and right go through its addresses, up and down through the coins. On a poem or a long text up and down move the words.
- **Swipe or tap**: a swipe moves things with weight, as before. A tap on an arrow goes one step, on a long text most of a screen. A tap on the name goes back. The arrow of a way that is at its end is faint.
- **It gets bigger under a finger**: low where the arc is only for a tap, taller with a pad, taller still while a finger swipes on it, and back when it lets go. What stands over it makes room.
- **A tip**: the first pad says "Swipe here to move" for five seconds in place of the page's name, once, when the guide is on.
- **A poem** has nothing over it any more: the round arrow that covered the line under it is gone.
- One place for all of it: arc_pad and bottom_arc in shared/styles.js, js/circle-roll.js here and main/roll.c on the puck.

## v1.1.451 (2026-12-26)

A newer picture for a shared link.

- **Whoever is sent jonemo.com** now sees Jonemo with the coins, a poem in turquoise and an open Ethereum address dropped around him, some lying over others, as they fall in the app.
- The app itself is as it was in 1.1.450.

## v1.1.450 (2026-12-26)

Jonemo has a new look, a code is in the center of its circle, and every coin opens in white on its own color.

- **His look**: windblown hair, and with it a baseball cap or none, each with big round headphones, ear buds or neither. The cap has a solid dome with our circle as its badge, and a softer visor, half way between the two colors of the screen. Settings > Display > Face has a check mark for each; headphones and ear buds take turns. To start with there are only his eyes, as before.
- **The screensaver** goes through all six looks, over three shows. His ear buds have an entrance of their own, and the headphones go on under the cap: it flies up, and comes down on top. He bats his eyelashes a few times, and then they are gone.
- **Open coins**: each coin's screen has its marble's own two colors, the code too. Bitcoin is white on a deeper orange, so that the code reads well.
- **His eyes are a little lower** at the top of a screen, below the shine at the edge, and the headings made room for them.
- **The poem's screen is turquoise** with dark writing, the other way round when Dark mode is switched, and its bottom arc and the circle that takes the poem are its inverse. One setting, poem.pair in shared/styles.js, to change at any time.
- **What he says about the bottom arc**: 
- **One pair of eyes**. The way Home is a small bar bent along the rim. On a screen with a code his eyes are on the middle line or not there, never beside the code.
- **The code of an address is in the exact center**, the address stands over it, and its round buttons are two on each side.
- **The opening**: his eyes come once and stay the same ones all the way to Home.
- **The bulb** of Dark mode has no filament, and it is in his show too, beside the switch for the light.
- **Settings** has a way back on every page.
- http://jonemo.com goes on to https by itself.

## v1.1.449 (2026-12-26)

A new picture for a shared link.

- **Whoever is sent jonemo.com** now sees Jonemo himself, with his new windblown hair, waving, and around him coins, a poem and the app's first screen.
- The words beside it are new too: "Meet Jonemo", "Turn any text into a crypto seed phrase." and "Sign offline. Open source."
- The app itself is as it was in 1.1.448.

## v1.1.448 (2026-12-26)

The app lives at jonemo.com.

- **Its own address**: https://jonemo.com opens the app, and www.jonemo.com, johnemo.com and www.johnemo.com lead there. The old address, odotan.github.io/cards, forwards to the new one, with whatever stood after it. The file CNAME tells GitHub the name.
- A browser keeps what an app saves for each address by itself, so colors, settings and a saved watch key start fresh at the new one, and a copy on a phone's home screen has to be added again from there. A wallet is not kept by the app, so nothing of one is lost.
- The pictures and texts of a shared link name the new address, and so does the one place that says where the app is (shared/menu.js, app). The puck's code for On my phone takes it from there in the puck's next file; until then its code leads to the old address, which forwards.

## v1.1.447 (2026-12-26)

A new file for the puck, with everything the web app got since 1.1.442. The web app itself looks the same.

- **The puck's first screen**, its clock, the poem whose words change in place and Interaction on one page stand in esp32/CHANGELOG.md.
- The clock's words, its rows and the names of the months are in the shared list of screens (shared/menu.js), marked as the puck's alone: a phone has its own clock.

## v1.1.446 (2026-12-26)

He is the guide in the web app too, texts keep clear of the edge, and the app's icon is his face. Web app only.

- **On a screen of circles** his eyes come up, a small mouth speaks and two short lines appear with it, like "Hey there, pick any circle to start." Then he goes through the circles one by one and looks at the one he names. What he says is written in one place for both (shared/guide.js), and he does it step for step as on the puck.
- He comes by himself the first three times a screen is opened, and after that only when nothing is touched for six seconds. A touch sends him away at once. A tap on his eyes or on the screen's name, and he says it again. On Home a tap on his eyes still starts his dance.
- Where there is no room for him, and on pages to read or fill in, he stays away.
- **Settings has Guide**, on and off, as on the puck. It is on to start with.
- **Rows of text** are about equally long everywhere, and none comes near the shaded edge of the round screen. One rule breaks them all (js/circle-rows.js): a row is no wider than the screen is at its height. 21 screens had one too near, Your words among them; a check that goes through 60 screens in four window sizes finds none now. A long title is a little smaller or stands a little lower.
- **The app's icon** is his face with hat and headphones, in place of the two old cards. Added to a phone's home screen, the app opens by itself, named Phrase to seed, always at the newest version.

## v1.1.445 (2026-12-26)

A word of the poem changes where it stands, the bulb is on Dark mode, and a shared link shows his face. Web app only.

- **Tap a word of the poem** and another one rolls in at its place, picked at random with the same randomness that makes the phrase, so the poem stays as strong. Move a finger up or down on a word and it rolls through all that fit. Hold it, and the big wheel opens as before.
- The poem never moves to other rows meanwhile: only the word's room grows or shrinks. A long poem still scrolls from every other word, from the margins and with the round arrow. From the keyboard, Enter takes another word, the arrows roll it, and Shift and Enter open the wheel.
- **The big wheel** has a circle, Random word.
- **Dark mode in Settings** has the same bulb as his show, in place of the circle of 1.1.443: lit in light mode, its outline alone in dark mode. One part draws both (js/circle-bulb.js).
- **The picture of a shared link** is new: he dances on the round screen, with hat, headphones and a grin, as the app draws him.

## v1.1.444 (2026-12-26)

Stop bounces, and circles stay off the texts. Web app only.

- **Stop keeps bouncing** while poems are tried for a hidden wallet's order, calmly and without end, under the count and its bar and never over them. A tap a little beside it counts too. The order and the count stand a little higher, to give it room.
- **No circle comes to rest on a text**. Where circles would lie on one, they are a little smaller. One that a finger leaves there glides back to its place.
- Two new checks go through 60 screens, in four window sizes, and fail when a letter is under a circle. None is.

## v1.1.443 (2026-12-26)

The web app opens as the puck does, and Dark mode has its flipping circle. Web app only.

- **The opening**: the ring draws itself, the ball lands on it and stands still, the ring grows and lets it in, two colored balls slide out from behind it, and all three grow into Home's circles. Same sizes, order and times as on the puck, from one place (shared/styles.js opening); js/circle-opening.js moves the balls.
- It plays once in a new tab or window, in the colors of dark or light mode. A tap or a key skips it from any point. A reload in the same tab goes straight to Home, and so does a phone set to less motion.
- **Dark mode in Settings** shows the circle he chose in place of On and Off. A tap flips it once, and the mode changes while it is seen from its edge.
- **A link with #create** opens the app at Create a wallet, with Home under it. The puck's On my phone code leads there.

## v1.1.442 (2026-12-26)

The puck has his show now, and the show has one switch. Web app and puck.

- **The puck** dances: 1.1.442 is its first file since 1.1.427. What is in it stands in esp32/CHANGELOG.md.
- **The switch in his show** is a bulb, the same bulb on and off. On, it has a Y in it and five short rays. It draws in and comes back when you tap it.
- **Dark mode is out of the show** and only in Settings. Where the web app never dims by itself, as it comes, the show has no switch, and the first tap ends it.
- **His headphones** have a taller band, so that it stands clear of his face. His face is as large as it was, and the hat sits on the band as before.

## v1.1.440 (2026-12-26)

A seed goes to the puck by sound, and a hidden wallet has a beginning and an end. Web app.

- **Play to my puck**, under Your wallet: scan the lock that the puck shows at Seed by sound, then play. Only that puck can read the sound; without the lock nothing plays. The wallet that shows is the one that goes, with its passphrase if there is one, and at the end both screens show the same eight letters and digits. Checked with the puck's own code for 12 and 24 words, with and without a passphrase, and for both wallets of a hidden one.
- **Your order**: the numbers stand in three rows of eight, each in its own column, also in the Classic view. Type my own opens them for typing. A wrong order is told by its numbers: "7 is there twice, and 12 is missing."
- **The circles stay above the phone's keyboard** while something is typed, on every screen, and one tap on a circle works at once.
- **Making a hidden wallet ends**: write down the poem, write down the order, open the wallet. From there Back goes Home, also after making an ordinary wallet. Going back halfway asks first.
- **Opening a hidden wallet** is under I have a wallet: the poem, then the order. Home says which of the two wallets is open.
- **Nothing dims by itself**, and his show starts after 20 seconds instead of 5. Times set by hand stay.
- **The switches in his show**: the bulb is lit when the lights stay on, and a half circle that flips is dark mode, with no gray circle behind them.
- **Copy** on the words and the poem is a plain icon with no circle.

## v1.1.439 (2026-12-26)

A poem longer than the screen can be scrolled. Web app.

- The poem has an area of its own between its name and the circles. It is written as big as fits there; when it is longer it moves with the finger and runs on a little, and a mouse wheel moves it too.
- While there is more below, a small arrow pointing down floats over the text in the gray circle of the camera button. A tap on it goes on.
- "How do I know this is the end?": a short line stands under the last row, and under the name it says how many lines the poem has, a line that wraps counted once. The words of a phrase have the short line too.
- A Copy circle: the poem alone, with its lines. Pasted back it gives the same words, whatever the line breaks.
- The circles are smaller and stand in the lower corners, so they no longer cover the poem.
- A finger on a page that is all in sight no longer moves the whole circle away.

## v1.1.438 (2026-12-26)

A new hidden wallet always has 24 words. Web app.

- The choice of 12 to 24 words is gone from the Hidden wallet screen and the Classic pop-up, with the line that rated each length. The explanation now ends: "To keep this secure, a hidden wallet always has 24 words."
- With a phrase of fewer words open, the screen says that it makes a new one with 24.
- A shorter hidden wallet that somebody already has still opens with its phrase and its order, but none is made.
- The page's own version number is right again: the file that holds it was left out of 1.1.437, so that release still called itself 1.1.436 and its list of hashes did not match it. Before every push the commit itself is now checked: its version, this list's top entry and every hash.

## v1.1.437 (2026-12-26)

The wheel for changing a word of the poem is over twice as tall. Web app; the puck gets the same in its next build.

- Five words at once, and the edges of two more. A swipe can start on any of them, and a tap on any of them brings it in front.
- A long list goes round: after its last word comes the first, so the wheel is always full.
- The two circles under it are smaller and stay in the corners. The feel of the swipe is as it was, and the wheel is still the one carousel, with a height of its own in shared/styles.js.

## v1.1.436 (2026-12-26)

The two switches in his show are round buttons, as the one that turns the camera round. Web app; the puck gets the same in its next build.

- The first tap in the show brings up a bulb, the lights stay on until it ends, and a moon, dark mode, side by side at the bottom. On, each stands in the gray circle of the camera's picker; off, it is the bare icon. Both can be on. The big arc that held them is gone.

## v1.1.435 (2026-12-26)

The switches come up with the first tap, the rim is the base blue, and his eyes are on every screen. Web app; the puck gets the same in its next build.

- During his show the first tap brings up both switches, for the lights and for dark mode, however bright it is, and he carries on. A tap beside them, while they are up, ends the show.
- The rim round the screen is the same blue as the face of the app, the base blue. With dark mode off it changes with it to the light blue, so it always stands out from what is round it.
- His eyes are near the top of every screen, over whatever is there, and shut when he falls asleep. They never cover a word: where there is little room they are smaller, or stand at the side. From one screen to the next they stay in sight, and his show starts from them.
- The circles on Settings are bigger: they fill as much of the screen as its name leaves.

## v1.1.434 (2026-12-26)

How big the round screen shows is yours to set, and a double tap zooms. Web app only: the puck's glass is its screen.

- Settings > Display > Size on screen: a slider from 10% to 400% of the window's shorter side, 95% to start with. The app opens at that size, and every screen comes back to it. The slider stands in the window and not on the round screen, so it stays under the finger.
- Two quick taps on an empty spot zoom in there, and two more zoom back out. Two quick taps outside the round screen always bring the usual size back. Double-tap zoom in Display says how much; it starts at twice as big.
- While it is bigger than the window, one finger on an empty spot moves the picture, and the bottom arc and the circles at the edge work as always.
- A tap on a circle or an arc acts at once. It used to wait a quarter of a second for a second tap.
- Swiping up from the bottom arc always goes back, however short the swipe.

## v1.1.433 (2026-12-26)

Dark mode has a switch. Web app; the puck gets the same switch in its next build.

- In his show, a second switch stands beside the one for the lights, with a moon: Dark mode. Both come up and are tapped in the same way. He goes on dancing while the colors change.
- Settings has the same switch, Dark mode, on to start with. It is one setting, so the two always agree, and it is kept.
- With dark mode off, the two colors of every circle change places, and so do those of the big circle outside. They pass softly from one to the other. Coins keep their own colors, and the rim stays dark.
- A page with a code to scan is always dark on light, in both modes, so every scanner can read it.

## v1.1.432 (2026-12-26)

The words of a phrase line up, and can be copied, and the round screen has a rim like the puck's. Web app; the puck gets the lined-up words in its next build.

- Wherever the words are listed, in Create a wallet and in Your wallet, each column starts at one left edge, as in the old cards. The numbers stand in a narrow column of their own, smaller and in a quieter color, so the words read alone.
- Beside the words is a Copy circle. It copies the words alone, with one space between them, and shows a check mark, as it does on an address.
- On the new words the circles stand under the list and no longer touch it.
- Around the round screen is a fixed dark rim, as the real puck has. It never moves or changes with a screen. When the screen dims, only the screen gets dark, not what is around it.

## v1.1.431 (2026-12-26)

Every circle has the same shading, and Interaction is one page. Web app; the puck gets both in its next build.

- Dark circles, like Game, iPod and Elasticity on the puck, had only a thin ring around them. All circles and arcs now have one curve: lighter where they face the light, deeper where they face away. A check goes through every circle of every screen and fails when one is not shaded.
- Settings > Interaction is the same page as Screensaver, with four rows: Fall time, Gravity, Elasticity and Inertia. The pages behind each are gone.
- Every change there drops a ball that falls as you have just set it, on the left and on the right in turn. A tap anywhere drops one from that spot, also on a number, which only a swipe turns there. The balls fall behind the numbers, bounce off each other, and the oldest leaves when there are more than seven.
- The big circle is back, ten times the round screen, seen when you zoom out: the plain base light color with a dark line around it. What is behind the round screen is that same plain color, with no sheen. Nothing from the round screen shows on it.

## v1.1.430 (2026-12-26)

The eyes you see are the eyes of the show. And his new look is the only one there is, on Home, on Face and in the show. Web app; the puck gets both in its next build.

- When the screensaver starts, his eyes stay where they are. The circles, arcs and words fade into the page, which keeps its color, and only then do the eyes move slowly to the middle and begin. A tap takes them back to their place, and the circles fade in around him. On a screen without his eyes they fade in at the top.
- One drawing of him: a small bow tie, a plain hat, the squarish headphones, a round nose and short lashes, all in simple lines with no dark edges. The jacket, shirt, earphones and earbuds are gone; who had something in his ears gets the headphones.
- Settings > Display > Face has a Hat. All of it is off to start with, as before: only his eyes.
- His mouth is a little further from his nose, 10% more room, and the bow tie makes way when he opens it wide.
- The hat sits a little over the headphones.

## v1.1.429 (2026-12-26)

He dances. The screensaver is his own show now, in the web app; the puck gets it in its next build.

- After the screensaver's seconds (Settings > Screensaver, 5 to start with) only his eyes are on the screen. Then one thing after another joins him: eyebrows, a mouth, lashes, a nose, hands, a bow tie, a hat and headphones, and with each he does more and quicker, until he dances. A whole show takes about three and a half minutes.
- Tap his eyes on Home, and he puts on his headphones and dances right away, with the lights on for that show.
- A tap ends the show and the same screen is back, just as it was. That tap presses nothing.
- Dimmed: a tap brings back the light, with a switch that keeps the lights on for the rest of the show. The screen goes dark only after one whole show.
- He never comes over a screen in the middle of something, like making a wallet, your words or a payment, nor over a code or the camera. No circles move about there any more either.
- He always plays on the darker of the screen's two colors, so his eyes are light with a dark pupil.

## v1.1.428 (2026-12-26)

Nothing shows outside the round screen any more, and every screen is in the same circle, as on the puck. Web app only; the puck stays at 1.1.427 until its next build.

- A mask: whatever is drawn is cut off at the edge of the round screen, at rest, in every move between screens, and when a circle is thrown.
- Every screen is in one circle of the same size. Pages with much on them, as a poem, your words or a payment, used to open in a bigger one that went past the sides of the phone. Now they write smaller instead.
- The circle takes 95% of the screen's shorter side, so on a wide window the height decides. It was the whole width of a phone before.
- The big thin circle that stood far outside, seen when you zoomed out, is gone.

## v1.1.427 (2026-12-26)

The whole app is one map of circles now, puck and web app alike: Back at the bottom, one move in and back.

- What you tap comes over the screen, and the screen it came from sinks into the arc at the bottom. Going back is the same move the other way. Back is always there, with the name of the screen it goes to. No arrows.
- Settings has moved from a circle on Home into the arc at the bottom.
- His eyes have a light ball and a dark pupil on every screen. On a light screen the ball is a lighter tint of that screen, never white, with a thin line round it. Also the two small eyes in the arc.
- Every rounded edge is 7.5% of its own circle, and the arc at the bottom looks raised, not sunk.
- Addresses has all the coins from the start, with More coins as a circle above it that opens when you pick a coin up; throw a coin at it and it goes in. An open coin has two carousels, the coins at the top and its addresses at the bottom, and its address on three rows of the same length, with the capitals each coin has.
- Everything that takes a while shows the one progress bar, with his eyes over it; the ring is gone. While he works out your addresses, the bar keeps clear of the circles.
- The puck's page Ready to sign is called Sign a payment, here too.
- Puck 1.1.427 has all of this as well, see esp32/CHANGELOG.md: esp32/release/puck-v1.1.427.bin (sha256 170212366d04ec046e2fb2ec707a447e65eac45a5e9e58315a91278a43065907).

## v1.1.426 (2026-12-26)

He starts with only his eyes, on the web app and the puck alike: no eyebrows, no mouth, nothing else. Who still had exactly the old start, eyebrows and a mouth, gets that too, once. What you chose yourself on the Face page stays.

The rest of this version is on the puck: it no longer freezes, everything moves smoothly again, and no snow shows at power on.

## v1.1.425 (2026-12-26)
A circle on top of another one hides the shading of the one below, and screens change a fifth faster.

- The shading round the edge of a screen is part of that screen now. A marble, a coin or the bottom arc that lies on top of it hides it and has only its own.
- A tapped marble gets the rounded edge of a screen as it grows into one.
- Opening a screen, going back and the arc coming up take 20% less time. One number in shared/styles.js sets it for the puck too.
- More coins: 12 of the 16 coins have a white logo, so tapped they all turned into the same white. Each has its own now, a breath of the coin's color.
- Mouth is one switch on the Face page, and with it on he smiles and frowns by himself now and then. A saved Smile counts as on.
- In this change log, code stands in a box only when it is shorter than 10 lines. The old sample poems are plain text now.
- Puck 1.1.425: a growing circle's edge is smooth, see esp32/CHANGELOG.md: esp32/release/puck-v1.1.425.bin (sha256 cbe28aadca0cc3c85facf9b7af7aae71b7798cdf3db4f4ec738be82569cfdd55).

## v1.1.424 (2026-12-26)
He starts with eyebrows and a mouth, and arcs are rounded on both sides, like a thick coin.

- On a phone that never opened the Face page he now starts with eyebrows and a mouth, everything else off. What someone chose there stays.
- Mouth and Smile are one choice on the Face page: No mouth, Mouth, Smile. A saved Smile is kept.
- The bottom arc has a rounded edge along its inner side too, not only at the rim.
- The rounded edges are now 10% of a coin's width, 7.5% of the screen's and 5% of the arc's.
- His eyes keep looking at the last spot you touched for 6 seconds, then wander.
- Add coins is called More coins again. When none are left it says "You've added all the coins".
- The puck has the map of connected circles in this version; the web app gets it next.
- Puck 1.1.424: esp32/release/puck-v1.1.424.bin (sha256 f9cf002f9c5236b8e43a71777d9892595c1df7cfd7b29fd2676d5abfd36f0156).

## v1.1.423 (2026-12-26)
The dome: the round screen, the marbles and the coins look curved, like a pin badge.

- Each screen is shaded round its rim in its own color, and so are its arc, its marbles and its coins.
- Settings > Display > Dome picks how strong: Off, 1x, 2x, 3x, right in its marble. It starts on 3x.
- The rounded edge takes 12.5% of a coin's width and 6.25% of the screen's. With Flat look on there is no dome.
- A QR code and the address under it keep their plain colors at every strength.
- One carousel: the Screensaver's is now a part of its own, and every number and word that turns uses it.
- Puck 1.1.423 has the same: esp32/release/puck-v1.1.423.bin (sha256 5a1dcbe8d611cd605a787b01c3967729499fac6a54fcc6f1b36c425f6b4f6738).

## v1.1.422 (2026-12-26)
The bottom arc reaches all the way to the edge of the circle.

- The thin line of the screen's own color under the arc is gone, on every screen, in the zooms and in the view from outside.
- An address moved by a finger is drawn up to the very edge too.
- Puck 1.1.422 has the same: esp32/release/puck-v1.1.422.bin (sha256 b7ebb146849e9f1d0c14590abe31ab8355740aa64cde9b8f3c942a264ceda370).

## v1.1.421 (2026-12-26)
No arrows anywhere, and Home is just his eyes and the marbles.

- The bottom arc shows only where it leads: the page's name, or the two eyes for Home, in the middle. Tap it, or swipe up from it.
- The arrows beside the dots of Phrase or seed?, Why it is safe, Verify it and Offline copy, and the two on an address, are gone. Swipe, drag with a mouse, or use the keyboard, as before; the dots stay.
- My colors: the two arrow buttons are gone. The whole palette stands as dots over the big color: swipe sideways, or tap a dot.
- Classic view: no arrows beside the coin and the number of words, and the way back to the circle shows the two eyes.
- Home has no Welcome and no arc:. The marbles rest on the rim.
- Puck 1.1.421 has the same: esp32/release/puck-v1.1.421.bin (sha256 09e260838491537706dab5784bc62e0f1637481ffa1c1cd3865503ce4271d15d).

## v1.1.420 (2026-12-26)
Four pages under Settings open again: Phrase or seed?, Why it is safe, Verify it and Offline copy.

- Since 1.1.417 the circle stopped with an error when one of them was opened. The part that turns their pages had been moved, and they no longer found it.
- A coin tapped in the first second after a new wallet is made waits for its address instead of showing an error.
- Every screen of the web app is now opened by a test before a release, with and without a wallet: phrase-to-seed-tools/puck12/every-screen.mjs, and api-names.mjs beside it.
- Puck 1.1.420: the same as 1.1.419 apart from its number, so there is no need to flash it: esp32/release/puck-v1.1.420.bin (sha256 f68449779e3d551e14f8a4faa2e9682634d91f43b15f2e16b162f70c9a957263).

## v1.1.419 (2026-12-26)
The puck's opening ball stops on the ring again. Nothing in the web app itself changed.

- Puck 1.1.419: in the opening, the ball lands on the ring, comes to a full stop and stays there for about 0.7 seconds before it drops in: esp32/release/puck-v1.1.419.bin (sha256 f83e7fe8a95ef1b338634183020a070ac030ebb85deac14ae1dc79765e67ac97).

## v1.1.418 (2026-12-26)
He can wear headphones, earphones or earbuds, and the puck's opening can be followed ball by ball.

- Settings > Display > Face has three more check boxes: Headphones, Earphones (with a cable) and Earbuds. One pair at a time: checking one takes the other off. All off to start with. They go with every other part, the jacket and tie too.
- The list of check boxes scrolls under him, and he stays where he is.
- Puck 1.1.418 has the same: esp32/release/puck-v1.1.418.bin (sha256 c99641baa1b06e8ca5f6ee84daf1f37d96e7fcb6d79694091167c62e91c7f2f3). Its opening is slower too: see esp32/CHANGELOG.md.

## v1.1.417 (2026-12-26)
An address stands straight on its coin's color, one below the other, and every coin has its own logo's colors.

- Tap a coin and the whole screen is that coin's: the QR code, bigger than before, and all the letters of the address, with no circle round them. Swipe up for the next address, down for the one before. A small arrow shows where there are more. Another coin is one Back away.
- The code moves with the finger and always rests on whole pixels.
- The coins have the colors of their official logos, all 16, and Add coins turns a tapped one to its inverse. Where each color is from is in shared/styles.js.
- An address screen is always dark on light, so that every phone reads the code.
- The round cards that turned sideways and up and down are gone, with their code and settings.
- Puck 1.1.417 has the same screens and colors: esp32/release/puck-v1.1.417.bin (sha256 69b35a0234cb2edf631cb4ea034155fb5f438e76f703dfdcb98c063643b4bade).

## v1.1.416 (2026-12-26)
He can wear a jacket, a shirt and a tie, and Face is one page of check boxes.

- Settings > Display > Face is one page now, with a check box each for eyebrows, eyelashes, nose, mouth, smile, shirt, tie and jacket, in place of a marble for each. He is at the top and changes as you check.
- Only his eyes are on to start with. A part you switched yourself before stays as you left it.
- Jacket, shirt and tie are new, each on its own or with any other, in the screen's own two colors. He wears them on the first screen, behind the marbles, and puts them away while he stretches out to tell something.
- Smile is new too: his mouth, smiling.
- QR codes are sharp on every phone: each square is the same whole number of the screen's own pixels, the most that fit, and starts on a whole pixel, also after a zoom. Before, a phone with three pixels to a point drew the circle's codes at two and stretched them. One part draws them all, js/qr.js.
- Puck 1.1.416 has the same page and clothes: esp32/release/puck-v1.1.416.bin (sha256 6fbf86cd9c634c07f2d1e4b4c2f76ac2b7bad0ddec564f9bb0835cf425e9bcb1).

## v1.1.415 (2026-12-25)
He makes faces, and he stretches out into a bar to tell something short.

- His face shows how something went or asks for care, over the title of the screen: pleased when a payment is sent, careful before a payment, before the private key is shown and before a wallet is removed. The title and the words are all still there, a little lower.
- The bar is his face and a few words in one pill. On Home it tells the news, such as "Wallet removed", and closes by itself. While something runs it shows in the place of the line that was there: working out your addresses, working out a payment, sending it, playing a sound to the puck and looking for a hidden wallet's poem. Where it is known how much is done, a line fills round it.
- On Home the bar waits until no marble is in its way, and closes if one comes.
- Puck 1.1.415 does the same: esp32/release/puck-v1.1.415.bin (sha256 cab9f35bf8d0bee99486aed745af4534c85de153ad93b7a35609c15f0470e709).

## v1.1.414 (2026-12-25)
The bottom arc says where it leads, he has eyebrows and eyelashes, and the hidden wallet and the passphrase are in the circle.

- The bottom arc shows an arrow and the name of the page it goes back to, in that page's color; when it leads Home, two small eyes stand in place of the name. "Back" is no longer written anywhere on it. The arc keeps its one size: a long name gets smaller letters.
- Where the arc has a second word, such as Add, the cut sits a little right of the middle so that the name fits.
- He has eyebrows and eyelashes. Settings > Display > Face switches each of the eyebrows, eyelashes, nose and mouth on or off with one tap, with him at the top to see it; the nose and the mouth start off. When he sleeps, his lashes point down.
- Hidden wallet and Passphrase are marbles on Your wallet, with the same steps as the pop-ups they had. While a hidden wallet is open, a Showing marble switches between the actual and the apparent wallet, and Your words says what else is needed to open it again.
- Puck 1.1.414 has the same arc and face: esp32/release/puck-v1.1.414.bin (sha256 315fec96f4b473ba2d4cbd8d7a4d3da82283c86775151c45d3850f9e39a63933).

## v1.1.413 (2026-12-25)
Addresses are round cards on a carousel that turns both ways.

- Each address is a circle now, with the coin's logo, the address number, the QR code and the address inside it. The colors and the swipes are as before.
- The next address shows at the side and the next coin above and below, turning away and fading as the numbers on the wheels do, sideways and up and down alike.
- Share sends the round card.
- In My colors, the line under the big marble's letters no longer runs out of the marble.
- Puck 1.1.413 does the same: esp32/release/puck-v1.1.413.bin (sha256 ea1a0f71ca04f9e136003acdc8584a39f5d48a0e948543efc2c267c2b3fe993c).

## v1.1.412 (2026-12-25)
The eyes close like someone asleep, and the wheels show more of the next number.

- The eyes close with one lid that comes all the way down and rests low, in place of the two that met in the middle. The same for a blink and for sleep. The lid is the background's own color, so a shut eye is one curved line.
- Number wheels are less dark at the sides: with 40 in front, the 5 of 50 is clear and about half of its 0 shows through the shading. The size of the wheels, their numbers and the space between them are as before. The wheel of words in a poem keeps its shading.
- Puck 1.1.412 does the same: esp32/release/puck-v1.1.412.bin (sha256 27e8f1e8eb8b431818c9c212e63f011fb92dc6878476c74befcee9df7137c661).

## v1.1.411 (2026-12-25)
Each Screensaver time counts from the last touch, and the first tap only brings back the light.

- Start screensaver, Dim screen and Screen off each count from the last touch, on their own and in any order. Nothing is added up any more. Once the screen is off, nothing more starts until a touch.
- Extend QR time by is now Show QR. While a QR code is on the screen, none of the three happens until that many seconds after the last touch. The codes on the circle's own screens count too, which they didn't since 1.1.403, and so does the camera looking for one.
- New defaults: Start screensaver 5, Dim screen 10, Screen off 20, Show QR 30. A time you changed yourself becomes the sum it stood for, at the nearest step on the wheel. One still at its old default takes the new one, and a row that was Off stays Off.
- On a screensaver gone dim or dark, the first tap brings the light back and the second ends the screensaver. Without a second tap it dims and goes off again, counted from that tap. In every other case one tap is enough, and no waking tap presses what is under it.
- Playing to the puck, and holding a finger on the screen, count as using it.
- Puck 1.1.411 does the same: esp32/release/puck-v1.1.411.bin (sha256 06eefcfc037d8b1627c0d6d4eca51c37fea1412ccd5b9eccae789bb07cb53595).

## v1.1.410 (2026-12-25)
The bottom arc's whole circle is part of the zoom.

- Tapping a marble now shows the whole circle that the next screen's bottom arc belongs to. It grows with the marble until only its top is left inside, which is the arc. The arc no longer slides up afterwards; only its arrow fades in.
- Back runs it the other way: the arc shrinks with the marble, its whole circle shows, and it fades away.
- A screen that opens without a zoom still has its arc rise from below.
- Puck 1.1.410 does the same: esp32/release/puck-v1.1.410.bin (sha256 5dcd53bdf708057ed592e199d0177680d111dac3d301f5f515c3cb2eea6880b1).

## v1.1.409 (2026-12-25)
Marbles settle in 1 to 2 seconds, wheels look round, and Gravity is back.

- Marbles settle in 1 to 2 seconds. A fall takes 0.5 seconds instead of 1, the last tiny bounces are left out, and everything else keeps the pace of the fall. New defaults: Fall time 0.5, Elasticity 0.5, Inertia 1.
- A throw always turns back before the line of the 10 times circle, in every direction, and a gentle one goes one to two diameters of the circle. The speed of a throw is read from when the finger really was there, not from when a busy phone passed it on, which made a gentle flick look far too fast.
- Gravity is back under Settings > Interaction, beside Fall time. They are one number seen two ways, so turning either turns both. On Gravity, Fall time and Elasticity a marble drops from the top after every change, so it is felt at once; tap or throw it to try again.
- Wheels look round: what is on them lies on the surface of a drum, so the next numbers turn away, their outer digits smaller, half size at the very end, and fade into the sides. The same on every number wheel and on the wheel of words in a poem. The address cards are shaded the same way.
- The Screensaver's rows read Start screensaver, Dim screen, Screen off and Extend QR time by, each with its seconds, and no small s.
- The screensaver is slower: it never stops, and a marble meets another about once every 1 to 2 seconds, whatever Fall time says.
- Shut eyelids have the exact color of the background. Only the thin line where the two meet shows.
- Puck 1.1.409 does all of the same: esp32/release/puck-v1.1.409.bin (sha256 b5caa1c5e53d4ec93c061ea61e2fd4be29c0dce5f7d3790eeda94f78ca3775ad).

## v1.1.408 (2026-12-25)
The version number is back in the corner.

- The version shows in the bottom right corner of the web app again, on every screen, in the base colors. It is also still under Settings > About.
- On the puck it stays only in About. Puck 1.1.408 is the same as 1.1.404 but for its number: esp32/release/puck-v1.1.408.bin (sha256 0cfcf691c41931506f73d23eba699466b879780b184c716ab14a52838db082e8).

## v1.1.407 (2026-12-25)
Paying with the puck stays in the circle.

- With a watch key open, Send no longer leaves for the old square page. One screen shows the payment and goes a step at a time: scan the puck's lock, play the payment to it, scan the code it shows once you have signed, then send.
- The signed payment is checked against the one made here before it can be sent, as before. A code that isn't a whole signed payment says so in plain words.
- As a QR code shows the payment for signing on an offline phone instead of the puck.
- The money that comes back is now called Back to this address, on both views.
- Puck 1.1.407 is the same as 1.1.404 but for its number: esp32/release/puck-v1.1.407.bin (sha256 0a74d075b6e25e559be3668fc0a9fdddf5f634488272108dfd0e6d933bf980a8).

## v1.1.406 (2026-12-25)
Everything under Settings stays in the circle.

- Phrase or seed, Why it is safe, Verify it and Offline copy open inside the circle, no longer on the old square page. Each is a few pages on the carousel: swipe sideways, tap a side or use the arrow keys, with a dot for each page.
- Verify it runs its own checks and shows on each page whether this copy gets the same words and addresses. The commands have a Copy marble, and Offline copy has a Download marble.
- Sound test is in the circle too: type a text, play it to the puck, type live, or scan the puck's key to encrypt it.
- The words are the same as before, written once for both views; only pointers to a place on the old page are changed.
- Puck 1.1.406 is the same as 1.1.404 but for its number: esp32/release/puck-v1.1.406.bin (sha256 b345ec7c7b8cd8e25c4b593aa867db73052955a60a21113699744b521ad501cb).

## v1.1.405 (2026-12-25)
Tap a word in the poem to change it.

- A word of the poem changes inside the circle: tap it where it stands, and a wheel turns up and down through the words that fit there and still rhyme. The line above shows how it reads. Type my own puts any word of yours in its place.
- The poem is no longer opened as a text field, so the Change a word marble is gone.
- Changing one word leaves the others changeable, and "a" or "an" before it follows the new word.
- With a keyboard or a screen reader, every word of the poem is a button.
- Puck 1.1.405 is the same as 1.1.404 but for its number: esp32/release/puck-v1.1.405.bin (sha256 ffe4b427bbdc234209cc61972371afcd07651a42ef10b64d68db63c5dfd204b9).

## v1.1.404 (2026-12-25)
Marbles that fall like marbles, and the screensaver is back.

- One steady gravity from the moment a marble is let go: falling from the top of the circle to the bottom takes 1 second. Nothing hangs in the air and then snaps down.
- Settings > Interaction has Elasticity, 0 to 1: how much of its height a bounce gives back. It starts at 0.4, and at 1 nothing is lost. Fall time, 0.1 to 4 seconds, takes the place of Gravity.
- A marble can be thrown out of the circle on any side, not only up, and it always comes back. Straight up it can go about 9 circles high, so zoom out to watch it.
- The big circle, 10 times the size, has a line round it when you zoom out. It had the page's own colour, so it could not be seen.
- The screensaver is back: the eyes shut, then the marbles bounce around with an Elasticity of 1, for as long as nobody touches them. A touch slows them and they sink to the bottom.
- A coin goes into Add coins when you drop it there or throw it at it, not when it is thrown past it.
- For a screen reader, a second wallet now says its own address.
- Puck 1.1.404: esp32/release/puck-v1.1.404.bin (sha256 bcd32b24a7a70be229e4e0c80537be4116c34279e3e8f846aa59d99933e828f9).

## v1.1.403 (2026-12-25)
Your wallet inside the circle, and addresses on a carousel.

- An open wallet no longer leaves for the old square page. Use this poem, Use these words and a scanned key all open Your wallet in the circle, with Addresses, Your words, Watch key and Remove. The addresses and keys are the same as before.
- Addresses are a carousel, like the numbers under Screensaver: the coin's other addresses stick out, shaded, at the left and the right, and up and down turn to the other coins. Arrows at the sides of the code show where there is more. Arrow keys work too.
- An address shows its amount for Bitcoin, Ethereum, Dogecoin, Litecoin and Dash, and says so when it can't be looked up.
- Its marbles are Send, Copy, Share and the eye, which asks before it shows the private key and hides it again by itself.
- Send zooms into its own screen with From filled in: paste or scan the address, type the amount, pick the fee, then check it all on one screen before anything is sent.
- Add coins has the rest of the coins. Drop a coin into it to hide it, as on the puck.
- Text you type stands straight on the circle, with no rectangle.
- A setting with two states, as Letters and Flat look, is marked once in shared/menu.js and flips on a tap of its marble, here and on the puck.
- Puck 1.1.403: esp32/release/puck-v1.1.403.bin (sha256 7fb14199e8df5e8f2fde12edad5cef76c6ae01a8d95c79ea059b7dc651a93e1e).

## v1.1.402 (2026-12-25)
A line round the whole circle, and two eyelids that shut together.

- A stroke in the circle's own colour goes all the way round it, across the bottom arc too, so on every screen the circle reads as whole and Welcome stands out from the page. Its width is one value in shared/styles.js.
- The eyes have two lids, one from above and one from below, like visors that shut together in front, for a blink and for falling asleep and waking. The shape, the colours and the times are in shared/styles.js, and the puck draws the same.
- The eyes are the palette's own light colour, as on the puck.
- Interaction > Inertia works again in the web app: since 1.1.397 it had no effect here.
- Puck 1.1.402: esp32/release/puck-v1.1.402.bin (sha256 41ca4c932cdde19b91d2903b21d5b9dc88f6cce377b15eb5e1ef716e01c6e0b1).

## v1.1.401 (2026-12-25)
One bottom arc everywhere, and Interaction in Settings.

- The bottom arc is a little lower and exactly the same size on every screen of the web app and the puck, from one value in shared/styles.js. The way back from the cards page is the same arc too.
- Settings has a new marble, Interaction, with Inertia and Gravity. Gravity is the new name for Attraction, and your setting is kept. Letters stays under Display.
- Colors > Palettes: no ring round the palette that is on. Its name shows in full and the others are grayed, on the web app and the puck.
- Puck: marbles under Addresses no longer tremble, Add coins takes the place of Choose coins, a coin dropped into it goes away, one code for each address, and no Back on the iPod, which a long press leaves. The whole story is in esp32/CHANGELOG.md.
- Puck 1.1.401: esp32/release/puck-v1.1.401.bin (sha256 9b815eb59d27508df93737f61d3de9055b8e907aa2400d95f0d7bbfb8027d67c).

## v1.1.400 (2026-12-25)
The puck's motion, smoother. The web app itself is as in 1.1.399.

- Puck: the picture no longer goes through the slow outside memory, and no longer waits for the touch chip or the microphone, and every step of the marbles is drawn at once. Settings > Extras > About shows the frames a second and the slowest frame. The whole story is in esp32/CHANGELOG.md.
- Puck 1.1.400: esp32/release/puck-v1.1.400.bin (sha256 db909ffb8c261174842219e26f12e5c85d41c9162f160bb5a1892a110ad0af51).

## v1.1.399 (2026-12-25)
A flat look you can switch on under Settings.

- Settings > Display > Flat look: tap it, and every screen, marble, card and the bottom arc is one plain palette colour, with no sheen, shading or shadow. Tap again for the look so far, which is how it starts. It is one shared setting (flat in shared/settings.js) and one marble in shared/menu.js, so the puck has it in the same place.
- It takes the place of the switch 1.1.398 kept in shared/styles.js.
- Puck 1.1.399 is in this same commit: esp32/release/puck-v1.1.399.bin (sha256 e8cc94ab843e3fff08994a49a67a18e60f73b70fc8bddd60ceb94704b12ec082). It also shows each address and private key on one plain colour, with no square round the code.

## v1.1.398 (2026-12-25)
Back everywhere on the puck, palettes that change every open screen, a gentler way back, and poem lines that split near the middle.

- Back: shared/menu.js now holds the rule and the short list of screens without Back, with the reason for each. Both builds go by it. In the web app every screen but Home already had it; on the puck some fifty screens did not, and now do.
- Palettes: picking a palette now recolours the Palettes screen and every screen under it at once. Before, they kept the old palette's colours until they were opened again, so a palette seemed to do nothing. The palette that is on has its ring as soon as the screen opens.
- Going back: the circle shrinks back into its marble in 560 ms instead of 330, gently at both ends. The time is in shared/styles.js under zoom, for the web app and the puck.
- Poem: a line that wraps splits into rows of about equal length, close together, and a real new line has a gap. Both sizes are in shared/styles.js under poem, and the puck follows the same rule.
- Brightness starts at 50% (shared/settings.js); the puck reads it for a new start and a factory reset.
- A flat look, with no shading or shadows, can be switched on in one place for both (shared/styles.js, surface.flat). It is off.
- Puck 1.1.398 is in this same commit: esp32/release/puck-v1.1.398.bin (sha256 ce60763ad992fb05b22eeee181f7a9253badc50c4bb2ff9d7a99168217156435). Steady marbles in the Game, "Long press to exit" in Game and Sing, marbles that fall back when you let go, a code screen in one pair of colours, and more in esp32/CHANGELOG.md.

## v1.1.397 (2026-12-25)
Every Back is in the bottom arc, and the arcs have their names.

- Names: what was called the dome is now the bottom arc, in the code and in the shared files (shared/styles.js bottom_arc, shared/menu.js bottom_arc). shared/styles.js also names the top arc, the left arc and the right arc, kept for later.
- No Back in a small circle anywhere: the round button at the bottom right of the cards, which brought you back to the circle, is now the bottom arc too, in the base dark colour with the left arrow, across the bottom of the window. The cards page leaves room for it.
- My colors had a Done marble; it is gone, and its bottom arc is Back, which keeps the colors as you left them, as Done did. Its ring of colors now runs round the top and the sides only, so the bottom arc has the bottom of the circle to itself.
- The web app and the puck are now one release: this commit carries the puck at the same number, esp32/release/puck-v1.1.397.bin (sha256 0c46a7cd83a2a1d11cd014944b9ffd83274be8294028062bb526e87e9b12605f), and its source in esp32/, which replaces the 1.2.10 firmware that was still there.
- Puck: its menus, palette, Screensaver words and bottom arc now come from shared/menu.js and shared/styles.js; Back is the bottom arc on every screen, with no small round Back or X. The puck's own change log is esp32/CHANGELOG.md.

## v1.1.396 (2026-12-25)
The shared menu file now holds the puck's own menus too, and the QR wait has its own on and off.

- shared/menu.js gains the menus only the puck has: Sound (Microphone, Sound test, Set up again), Security (Export to the SD card, Delete the seed, Erase the SD card, Forget on restart, Factory reset) and Extras (Word list practice, Game, Sing, iPod, About), each marked for the puck only, with looks that mix light and inverse and never match their screen. So the puck can take every menu from the one file.
- With a QR code, wait another now has its own switch, qr_on, as on the puck: turning its wheel to Off sets qr_on to 0 and keeps the seconds for later.

## v1.1.395 (2026-12-25)
One menu file for the web app and the puck, and the bottom dome.

- One source: the new file shared/menu.js holds the menus: each screen's marbles in order, their words, sizes and looks (a palette colour by name, light or inverse), and which build shows each one. It also holds the default palette and its order, the Screensaver rows and their steps, and the bottom dome's words. The web app now reads Home, Settings, Display, Screensaver, Factory reset and Colors from it, and the page's default palette comes from it too. The puck's build can read the same file, so a label, an order or a colour changes in one place for both. A new check, phrase-to-seed-tools/check-shared.mjs, makes sure the shared files agree.
- Home colours: Home's marbles now have fixed looks from the shared file: Create a wallet Glacier, I have a wallet Burgundy, Scan watch key Sage and Settings Lavender, all light on Home's dark blue. Screens from the shared file keep the same mix of light and inverse looks every time, so the puck can match them exactly.
- The bottom dome: every screen has the big dome at the bottom of its circle, in place of the small round Back. It slides up from below when a screen opens (0.7 s, easing out, after a short wait), and the marbles rest on it, so it lifts them as it rises. Home's dome says Welcome; every other screen's dome is Back, a left arrow in the middle of the part you can see, which fades in as it rises. Coming back to a screen, its dome is already up. Its sizes and timing are in shared/styles.js under dome.

## v1.1.394 (2026-12-25)
The puck's Screensaver screen, no sleep sounds, both looks on every screen, a factory reset, and an eye outline you only see over a marble.

- Screensaver: the marbles are replaced by the puck's four number wheels, Screensaver after, Dim after, Off after, and With a QR code, wait another. Each label is on two lines, and each wheel's number sits in the middle of the circle. Swipe a wheel sideways, or tap the number beside it, to change it. The steps are the puck's: 1 s up to 10, then 5 s up to 20, then 10 s up to 10 minutes, with Off below 1 s. The wheels are one shared part, so every wheel looks and turns the same.
- With a QR code (new setting qr_s, 60 s by default): while a QR code is on the screen, the eyes wait that much longer before they fall asleep.
- Sleep sounds are gone. The eyes still fall asleep, quietly.
- Both looks: every screen mixes the light look (a palette colour with its ink) and the inverse look (the ink colour with the light colour on it) at random, so Settings is no longer all light. A marble keeps its look while its screen is open and when you come back to it, and a screen with two or more marbles always has both.
- Factory reset: a new marble in Settings. Its screen says what goes, and Reset everything removes everything this page keeps on this phone (settings, colors, balances and the watch key, every key that starts with phraseToSeed.) and opens the page fresh. Nothing of other pages on the same site is touched.
- Eye outline: the thin outline is painted with the circle's own colour, so with nothing under the eyes it can't be seen, and over a marble it shows.

## v1.1.393 (2026-12-25)
The eyes stay in sight over a marble, and the version is gone from the corner.

- Eyes: each eye has a super thin outline in the screen's dark blue, a fifteenth of the eye's size (about 1 px), so its edge shows over a light marble like Create a wallet. The eyes are now drawn on top of the marbles, as on the puck, so a marble slides under them instead of covering them.
- Version: the small version label in the bottom right corner is gone. The version shows only in Settings > About.

## v1.1.392 (2026-12-25)
Back to 1.1. This version is the 1.1.391 page again, exactly as it was, with only its version number moved on.

- Why: the 1.2 rebuild was worse to use than 1.1. On the phone it dropped back to Home after Create a wallet, Mnemonic phrase, 12 words, the Back arrow took about 10 seconds to rise, and the blue of the circle was wrong.
- What changed: index.html, shared/settings.js and shared/styles.js are the 1.1.391 files again (only PAGE_VERSION differs), and the 1.2 screen code (js/puck/, js/poem.js, js/seed.js) is taken off the live page.
- Nothing is lost: the 1.2 code is kept on the branch rebuild-1.2, at v1.2.22.
- The 1.2 entries below stay as the record of what was tried.

## v1.2.22 (2026-12-25)
The 1.2 screens now look as 1.1 did, drawn from one style sheet with one part for each thing.

- Sizes as 1.1: each screen's circle has 1.1's size (bigger circles for Settings, the poem, the words), marbles and writing are 1.1's sizes, and the screens you came from stay drawn round the open one.
- Looks as 1.1: the soft sheen on circles and marbles, 1.1's shadows, titles in capitals at the top, the note under the title, 1.1's poem lines and word grid, and 1.1's eyes on Home (bigger pupils that look round, follow a finger and blink).
- Marbles fall to the bottom and pile up as in 1.1, with calm contacts so they rest still; a throw flies up past the open top and falls back in.
- Back is the Done dome: a big marble below the circle whose top shows at the bottom, with only a left arrow in the middle of its visible part. It slides up slowly when a screen opens and the arrow fades in. The other marbles rest on it. It is the same on every screen, and Done is gone.
- Opening a screen is a slower, smooth zoom (0.75 s, easing in and out): the tapped marble grows until you are inside it, and Back shrinks it back out the same way.
- The version number shows only in Settings > About.
- The marbles no longer jitter: a marble that is held up and slower than what one frame of gravity adds comes to rest, so none creeps down a slope; a resting marble whose support moves away falls again, so gravity works the same on every screen.
- When a screen opens, its marbles start on the rim and the rising Back dome lifts them, so you see that they move.
- The watch key's code fills the circle so its detail scans.
- The drawing fills the whole browser window and follows its size, and a trackpad pinch on a computer zooms the circles, not the page.
- Seed words and the new 12 or 24 words are in 1.1's numbered three-column grid.
- Every look comes from shared/styles.js (new: layout, screen_zoom, sheen, sub, lines, grid, foot, the Back dome), with the puck's older keys kept until the puck moves to the new ones.
- Release checks: a new gravity check opens every marble screen, waits, and lifts a marble to the top to see it fall back and rest; every screen walked, every QR read back from the picture (the watch key's two codes alternate by the page's own clock), every colour a palette colour lit or shaded by the sheen and never white.

## v1.2.10 (2026-12-25)
A puck release; the page is unchanged apart from this number.

- Puck v1.2.10: the puck's screens written new from the screen map, with calmer marbles, QR codes with no square behind them and no white anywhere.

## v1.2.12 (2026-12-25)
The page updates itself again, written new for 1.2.

- Every 5 seconds it checks the live page's version, past any cache. When a newer one is out (all three numbers compared, so 1.2.12 is newer than 1.1.391), the version label says "ready" and the page reloads by itself at a safe moment.
- A safe moment: nobody has touched the screen for 3 seconds, nothing is moving, and no wallet, words or key is open, since a reload would clear them. A watch wallet is fine, since it opens again by itself.
- Every file now loads with the version in its address (?v=1.2.12), so a reload never mixes old and new files.
- An offline copy opened from a file never updates itself.

## v1.2.11 (2026-12-25)
QR codes with no square, no white anywhere, and the puck's marble physics (1.2.10 was the puck's).

- QR codes: the code's dots are drawn straight on the screen, in its writing colour, and the screen itself is the quiet zone round them. Every marble that opens a QR (each coin, Private key, Watch key) now takes the light look, so its screen is light and the dots are dark.
- The watch key is long, so it shows as two codes in turn (one QR, two at most), and Scan watch key joins them, saying "Read 1 of 2" in between.
- No white: the version label, the sheen on every marble, the page beyond the big circle and the camera button use only palette and base colours. The sheen now lightens toward base light and darkens toward the marble's own writing colour.
- Marble physics from the puck, kept in shared/styles.js as the one source for both: a stronger pull scaled to the circle, damping 2.2, a bounce only when marbles meet faster than 120 px/s, grip 0.3 on contact, and a full stop below 8 px/s. Contacts are solved four times a frame, so marbles at rest stay still with no jitter.
- New release checks: every QR on every screen reads back from the picture (five addresses, a private key, the watch key in two codes), and every colour on 63 screens is a palette or base colour or a blend of them.

## v1.2.9 (2026-12-25)
I have a wallet, the scanner and the watch wallet, written new.

- I have a wallet: Type my words takes your poem, your own words or BIP39 words. It tells you which it sees, then Open the wallet opens the same wallet as before. Scan a QR code reads a watch key, BIP39 words or a phrase.
- The one scanner: a round camera view in the middle of the circle, with only the front/back camera button under it, and nothing written over it. It starts on the main back camera; if nothing is read in 4 seconds it tries the 0.5 lens once and stays there. A message, like "That code is not a watch key", shows above the camera.
- Scan watch key: reads the watch key from your offline phone or puck and opens a Watch wallet straight on Home. It shows Balances (from public block explorers, with Check again), Receive with addresses and QR codes, the Watch key, and Forget it.
- The watch key is the only thing kept on this phone (in the same place as 1.1), so the watch wallet opens again next time; Forget it deletes it. A watch key can never spend, and a key that can spend is refused.
- Typing BIP39 words no longer shows them as Your phrase in the wallet.

## v1.2.8 (2026-12-25)
Mnemonic phrase and Your wallet, written new.

- Mnemonic phrase: 12 words or 24 words make new BIP39 words from the browser's secure random numbers, shown numbered in rows of three, with I wrote them down and New words.
- Your wallet: the one place for the open wallet, replacing 1.1's cards page. It sits straight on Home, so Back from it zooms out into Home's Your wallet marble, whichever way you came in. Home then shows Your wallet, Create a wallet, I have a wallet and Settings; Create a wallet or I have a wallet asks first, since the open wallet leaves the page.
- Receive: a marble per coin (Bitcoin, Ethereum, Dogecoin, Litecoin, Dash) opens its first address as a QR in base blue on base light, with the address under it, Copy, Share and Next address.
- Private key: it asks first, then shows the key of that address as text and a QR for 30 seconds, and hides it again.
- Seed words and Your phrase show what the wallet came from; Watch key shows the watch-only key as one QR, with Copy.
- Remove the wallet asks first, then clears it from the page.
- Keys come from the pinned libraries and js/wallet.js, unchanged from 1.1, so the same words open the same addresses. Nothing is stored or sent; the keys live in the page until it's closed or the wallet is removed.
- A screen's note now gets the room it needs under its text or QR, the eyes blink with round lids, and the release check walks 63 screens, with and without a wallet open.

## v1.2.7 (2026-12-25)
Create a wallet, written new: Any text, Your poem, Swap a word, Your words and Write it down (1.2.6 was the puck's).

- Your poem: a new poem maker for 1.2. It writes rhyming pairs of lines about one person or animal, from the big word lists with no joined words. Every pick is fair among the words still free and counted, so a poem is exactly as strong as the seed needs: 128 bits for 12 words. Another poem makes a new one.
- Tap any word to swap it. The words you can tap are underlined. A tap zooms into Swap, in the poem's inverse colours, with the word now, six others from the same list (for a rhyme, the same rhyme family) that aren't used elsewhere in the poem, and Others for six more. A word you pick yourself counts no bits, since it's your choice and not chance. If that leaves the poem short, Use this poem gives way to Add a line, which adds one more pair. The Change a word marble is gone.
- Your words: type any text in the circle, with its strength under it, then Use these words.
- Write it down: the poem or words to copy on paper, by hand or printed, then I wrote it down, which opens Your wallet. Your wallet comes next.
- Screens with text keep their marbles below it, and a screen's note has its own space under the title.

The new poems are a new design, so they read differently from 1.1's; a poem still makes the same wallet in 1.1 and 1.2.

12-word poems from the new maker:
- At home Jacob harnesses cracked yellow rats / And next he labels cool studded hats / He points at bushy dark bins / And later he hugs obedient smiling twins
- On Tuesday David buys obedient knotted snares / Just as he rescues foggy compact squares / He shines rough brown centaurs / Till he trades friendly cool floors
- That day the chicken amuses painted black stereos / And later it doodles cuddly golden tomatos / It observes windy shining fruits / And it inspects angelic yellow flutes
- At night Joel harnesses jagged silent twins / When he welcomes studded delicate fins / He knits beaming black slices / And now he feeds bustling yellow spices
- Next Noah frames famous green straws / And yet he impresses striped brown claws / He sniffs pleasing orange potatos / And now he brings hardy cloudy banjos

## v1.2.5 (2026-12-25)
Home and the way between screens, written new for 1.2 (approved the screen map). Home shows the eyes and four marbles: Create a wallet, I have a wallet, Scan watch key and Settings. Every screen on the map can now be opened and closed, though most are still empty. Settings shows its nine marbles, and Display and Phrase already change their settings with a tap.

- One way in: the pressed marble zooms up until it is the screen, in its own colour, and the new marbles pop out where they will rest.
- One way back: the Back marble, or pinching out below 0.6, runs the same zoom backwards from the view as it is, with the screen still showing inside its marble.
- Colours: each palette colour comes in two looks, normal (light with dark writing) and inverse (dark with light writing). Every screen mixes the two: the biggest marble takes the look that stands out most from the screen, and the rest alternate. No two marbles share a colour, and none matches the screen.
- Marbles pull together, bounce apart and can be thrown. They stay clear of the eyes and the title.
- Zoom: pinch round your fingers and it stays; a double tap zooms in smoothly where you tapped.
- All numbers come from shared/styles.js (marble looks, pop, open, title, eyes) and shared/settings.js, so the puck can follow.

The seven open choices on the map, picked as 1. A double tap zooms in where you tap, on the app and the puck.
2. One Learn marble in Settings holds Phrase or seed?, Why it is safe and Verify it.
3. Reset settings is a marble in Settings and asks first.
4. Create a wallet stays Glacier.
5. Watch key and Addresses live inside Your wallet on the app and the puck.
6. All three ways to sign stay: this phone, the puck by sound, an old offline phone.
7. The square version stays in the git history only; index.html is the one page.

## v1.2.4 (2026-12-25)
The app's phrase cleanup now matches the puck's character for character. Ignore punctuation turns punctuation marks into spaces and drops apostrophes, but symbols and emoji ($, +, a smiley) still count. Electrum's extra step for Chinese, Japanese and Korean is left out, since the puck can't do it. The two settings are renamed ignore_caps and ignore_punct in shared/settings.js, both still on by default. A test phrase full of accents and punctuation gives the same 12 words on both: canal cargo cable ski two polar scrap spell again embark goat dragon. Generator poems still make the same wallet as in 1.1.

## v1.2.3 (2026-12-25)
Two check marks for the phrase cleanup, both on by default: Ignore punctuation and Ignore capitals. With both on, it works as in 1.2.2. Ignore capitals on is how Electrum does it; Electrum keeps punctuation, so Ignore punctuation is our own step. Accents and extra spaces are always ignored. The defaults are in shared/settings.js (ignore_punctuation and ignore_case), so the puck uses the same ones. The check marks go under Settings > Phrase once the Settings screen is built.

## v1.2.2 (2026-12-25)
The phrase cleanup for 1.2. It works like the Electrum wallet's, plus no punctuation, with no switches: capitals, accents, punctuation, symbols and extra spaces don't count, so "Café, please!" and "cafe please" make the same wallet. Apostrophes are dropped (don't is dont) and other punctuation counts as a space (yes,please is yes please). After the cleanup, the seed is made as before: PBKDF2-SHA256, salt hiu-phrase-v1, 200,000 rounds.

A poem from the generator makes the same wallet as in 1.1, since it has no accents or punctuation. A release check confirms it on every poem word and on sample poems. Text you typed yourself with punctuation or accents makes a different wallet than in 1.1, where punctuation and accents counted. It's in js/seed.js, written new for 1.2, and the screens will use it once they're built.

## v1.2.1 (2026-12-25)
Numbered 1.2.1: under 1.2 the last number starts again at 1, so the next ones are 1.2.2, 1.2.3 and on. It went out as 1.2.392 a minute earlier, then was renamed.

Version 1.2 starts fresh. The app is called Puck now. This page shows only the base screen: the puck circle in base blue on base light blue, the eyes that look round, follow your finger and blink, and the version at the bottom right.

The screens come back one at a time, built fresh from the version 1.2 screen map once it's approved. The phrase-to-seed core, the poem generator and word lists, keys, signing, addresses, the pinned libraries and the shared looks and defaults (shared/styles.js, shared/settings.js) stay in the repo as they are. Versions 1.0 (the square cards) and 1.1 (the first circles, last one 1.1.391) are in the git history.

## v1.1.391 (2026-12-25)
No poem word splits into two real words any more. Written down, a word like keepsakes could be typed back as "keep sakes", which makes a different seed. 133 poem words are gone: trapezes, keepsakes and joined words like highways, keyboards, rainbows, sunflowers, handmade and waterproof, plus eight words whose only rhyme left with them (breezes, buckles, cards, frogs, moths, rafts, recliners, splints). Seven joined animal names (butterfly, firefly, goldfish, kingfisher, ladybug, seahorse, starfish), eleven joined relatives (grandmother, grandfather, godmother, godfather, stepmother, stepfather, classmate, schoolmate, playmate, teammate, babysitter) and three joined people (grandmother, grandfather, firefighter) are gone too. Grandma, grandpa, auntie and the rest stay. The reviewed list is phrase-to-seed-tools/bigdict/compounds.txt.

12 words:
- Charlie harnesses dark lakes  And later he chooses excited tranquil bakes  He treasures elastic white bonitos  But as his teacher serenades slippery grassy burritos
- The frog taps lasting yellow fins  And as its auntie cherishes transparent orange bins  It nudges shiny heavenly flags  But as its grandma cheers for enchanted blue stags
- With his grandpa Oscar lifts wacky gables  And soon he looks at hefty blue tables  With his grandma he rows tranquil invisible utensils  And yet he brightens compact golden pencils
- Cheers for Paul  And his orange hall  He tames fabulous wobbly dunes  But his teacher reaches milky baboons  He praises fast magazines  And so he splashes mild silver limousines
- At dawn Amelia sees playful yellow meteorites  As her grandma rinses serene red satellites  She sprinkles icy squishy chalets  But as she whistles witty bouquets

24 words:
- Meet Paul  And his chilly icy striped ball  With his best friend he sees slippery silver stereos  But he buys gorgeous patios  With his tutor he hugs triumphant sliders  And as he touches waxy pink spiders  With his grandma he reads about sandy transparent hams  Till he sculpts wintry rams  With his teacher he trails nutty pansies  And he harnesses glistening relaxed chimpanzees
- Tonight the duckling rocks rare red clubs  And as its grandma finds bouncy dark shrubs  With its teacher it mends kindly rugs  Till it inspects radiant jugs  With its mother it looks at shadowy silver spoons  While it sews mysterious purple baboons  With its tutor it locates handy yellow chateaus  So it pats watchful glowing patios
- At dusk the stork surprises bustling hatches  And so its little sister rocks luxurious furry thatches  With its auntie it praises hot brown goats  While it smells dusty choppy throats  With its grandpa it cherishes excited cheerful newts  So it studies festive pink flutes  With its nanny it buys dreamy quilted claws  But it celebrates nimble paws
- In the kitchen Jane measures soft restful caps  But as her coach looks for pleasing verdant straps  She invents thick bongos  But her grandpa glimpses furry crows  She shepherds hearty white screws  As her nanny looks at chunky husky canoes  She locates tiled comfy telescopes  While her grandma picks groovy red ropes
- Hooray for Jane  And her glittery blue plane  She rocks quilted crystalline coconuts  Till she hosts adorable huts  With her nanny she watches elastic hollow rhinos  And soon she entertains wintry white potatos  She counts stuffy shapes  And her auntie delights baggy golden grapes  With her grandma she touches angelic elevators  And yet she greets squishy thick gators

## v1.1.390 (2026-12-25)
A double tap zooms smoothly now. It eases in over a third of a second, the same speed and easing as opening a screen or going Back, and it's centred on where you tapped, so that spot stays under your finger.

## v1.1.389 (2026-12-25)
Every screen enters the same way now. Its marbles pop out where they rest, one after another, whether you got there by a tap, a spread, the app moving on by itself after a question, or a palette change. Only the very first screen, when the app opens, still has its marbles drop in. Back brings the earlier screen back as it was. Before, a screen reached any way other than the zoom (Make a poem, Type my own, 12 words, 24 words, Type my words, and the screen after Remove and go on) had its marbles drop in from the top. Make a poem also opens in its own colour since v1.1.388. The check before each release now walks every marble on every screen and stops the release if a screen's colour or entrance differs.

## v1.1.388 (2026-12-25)
A screen always has the colour of the marble you pressed. Before, seven marbles opened their screens through their own code and left the colour out, so the screen fell back to dark blue: Make a poem, Type my own, 12 words, 24 words and Type my words, plus Create a wallet and I have a wallet while a wallet is open. Now there is one rule in one place. The screen takes the colour of the marble you pressed, because the zoom goes into it. A screen the app opens by itself takes the colour of the last marble pressed, and Back restores the earlier screen's colour. Those seven marbles also zoom in now, like the others. Before every release, a check walks every marble on every screen and stops the release if a screen's colour differs from its marble's.

## v1.1.387 (2026-12-25)
The scanner no longer keeps switching cameras. It starts on the 1 lens. If no code is read after 4 seconds, it tries 0.5 once, behind the held picture, and then stays on whichever lens it's on until the scan screen opens again. The front camera never switches. Once you press the camera button, the scanner stops choosing for you.

## v1.1.386 (2026-12-25)
Back is one smooth zoom from wherever you are:
- **From the current view:** tapping Back, a two-finger tap or a pinch out now starts from the view exactly as you left it, zoomed in, zoomed out or moved. It plays the opening zoom in reverse into the marble you came from, with no jump to the starting position first. You land on the previous screen as it was, marbles in place.
- **Pinch to go Back:** let go of a pinch below about 0.6 of full size on a screen past the first and it goes Back that way. Above that, the view stays where you leave it. The camera keeps running until the scan screen has actually left.

## v1.1.385 (2026-12-25)
The scanner's lens swap is hidden now. An iPhone lets a web page use only one camera at a time, so 1 and 0.5 can't run together. What you see stays the same instead. When the scanner tries 0.5, its picture is enlarged twice as much, so it shows the same view as 1. At each swap, the last picture stays on screen until the other camera's first picture arrives, then fades over in a quarter of a second, so there's no black flash or jump. The steady zoom from v1.1.384 stays.

## v1.1.384 (2026-12-25)
Steady zoom:
- **No jumps:** a pinch only zooms and moves the view, smoothly, however far you go. It no longer goes Back, or opens a screen, by itself. Back is the Back marble.
- **Camera stays:** on the scan screen the camera keeps running while you pinch, and zooms with the circle.
- **Two-finger tap:** it still goes up a level, but only for a quick tap, never for a small pinch.

## v1.1.383 (2026-12-25)
The scanner chooses the lens by itself, on every camera view. The 0.5 and 1 buttons are gone, and only the front/back camera button stays, at the bottom middle of the round window. The scanner starts on 1. Until a code is read, it swaps between 1 and 0.5 every 2.5 seconds, since 0.5 focuses closer for a code held near the phone. With the front camera on it waits, and it carries on when you switch back. On a phone with only one back camera, nothing swaps.

## v1.1.382 (2026-12-25)
All three cameras are always on screen, on every camera view: 0.5 and 1 side by side, and the front camera button right under them. Switching to the front camera no longer hides 0.5 and 1, so any one goes straight to any other. The one in use has the grey circle: 0.5x or 1x for the back lenses, or the front camera button when the selfie camera is on.

## v1.1.381 (2026-12-25)
Free zoom:
- **Round your fingers:** a pinch now zooms round the point between your fingers and moves with them, not always round the middle.
- **It stays:** let go and the view stays where you left it, with no snap back. You can zoom out on Settings until the whole circle fits and leave it there.
- **Move the view:** one finger dragged on empty space moves the view.
- **Back:** pinching a screen past the first below 0.4 still goes Back. Opening a screen or going Back puts the view straight again.
The rule is in the shared style list.

## v1.1.380 (2026-12-25)
The camera lens picker is exactly the iPhone Camera one, on every camera view. It shows plain numbers, 0.5 on the left and 1 on the right, with no frame, pill or circle behind them. The one in use gets a grey circle and an x: 0.5x or 1x. Tap the other to switch. The camera swap button sits beside them. This is the toggle described in the shared style list.

## v1.1.379 (2026-12-25)
The scan screen shows no hint text under the circle any more. Text appears there only to show progress on a code in several parts, or when the camera can't start.

## v1.1.378 (2026-12-25)
- **Scan window centred:** the round camera view sits exactly in the middle of the circle.
- **Camera buttons back, iOS style:** the lens picker and the camera swap are back at the bottom of the round window. The picker has no frame round it, as in the iPhone Camera app: the lenses not in use are plain numbers, and the one in use has its number and × in a grey circle. Every scan in the circle view uses this one window.
- **One style list:** the new file shared/styles.js describes how the parts look: the biggest marble size, Back, the outer circle, the version label, the picker, icons, the scan view and QR codes. The circle reads its marble size cap, Back size, picker and version label from it, and the puck can read the same list. New screens take their looks from it.

## v1.1.377 (2026-12-25)
The scan window is only the round camera view now. The square guide, the text and the camera buttons are gone from inside it. When a code is found, its outline still lights up. If the camera can't start, for example with no permission, the reason shows under the circle instead.

## v1.1.376 (2026-12-25)
- **Colours that look different:** a palette you made can hold two colours that are nearly the same, like two pale pinks, so Create a wallet and Scan watch key could still look alike. Now two colours that look the same to the eye count as one. A marble skips any colour that looks like one already on the screen, or like the screen's own colour. If your palette runs out of different-looking colours, the rest come from the default palette.
- **Smaller biggest marble:** no marble is ever bigger than 82, halfway between I have a wallet (72) and the old Create a wallet (92). Create a wallet is 82 now. The bigger marbles on other screens (Any text, Make a poem, 12 words, Type my words, Your wallet) are capped the same way, and the order of sizes stays.

## v1.1.375 (2026-12-25)
The screensaver timings are in Settings > Screensaver, as on the puck. There are three marbles: Fall asleep (after 30 s), Dim (30 s later) and Go dark (a minute after that). Each counts from the step before. Tap one to move to its next step: 1 to 10 seconds one at a time, then 15 and 20, then every 10 seconds up to 2 minutes, then Off. With Fall asleep off, he stays awake. The Sleep sounds switch and its five kinds are on the same screen. The times use the shared settings keys, so the puck reads the same ones.

## v1.1.374 (2026-12-25)
You zoom into the marble you tapped, in its own colour. Since marbles stopped repeating colours in v1.1.370, a marble could show a different colour from its usual one, but tapping it still opened the screen in the usual one, so the yellow Colors marble opened a pink circle. Now every way in (a tap, a spread, a double tap) opens the screen in the colour the marble showed, and Back zooms out to that same marble. Inside, no marble takes the screen's colour.

## v1.1.373 (2026-12-25)
The circle interface is now version 1.1. The numbers keep counting; only the middle one changed. v1.0.317 was the last version of the square interface, and every version from the circle's first, v1.0.318, is now called v1.1.318 onwards, so this one is v1.1.373. The headings in this change log are renamed to match (55 of them, 1.1.318 to 1.1.372); the old commits keep their old names. The puck uses the same numbers from now on.

## v1.1.372 (2026-12-25)
If the circle view ever fails to start or to draw, it now says so. It writes the error to the browser console and shows a pink line at the top of the page, rather than quietly leaving the old page on screen. This is what happened in v1.0.370: the circle read the base colours under names the shared file didn't have yet, stopped on its first line, and left the old page showing. v1.0.371 fixed the names, and the circle now also falls back to Base blue and Base light blue if a base colour can't be read.

## v1.1.371 (2026-12-25)
Fix for v1.0.370: the default base pair in the shared settings file is now named default_base_blue and default_base_light_blue, the names the circle reads, so the first screen's circle and the page get their colours again. Each palette brings its own base pair; these two are the default, used by Pastels.

## v1.1.370 (2026-12-25)
Colors works as on the puck:
- **Colors:** no title. Your palette shows as a row of small dots, the base pair first, with three marbles: Palettes, Make one and My colors.
- **Palettes:** the puck's five: Pastels (the app's own), Nord, Catppuccin, Solarized and Dracula. Tap one and it is on at once, with a ring, and you stay there to try the next. Back keeps the one that's on.
- **Make one:** seven soft colours spread round the colour wheel from a random start, each with a deep writing colour of the same hue, shown as dots. Another gives a new set. Keep it uses it.
- **My colors:** as on the puck, each colour in turn, big in the middle with "Aa" in its writing colour. 24 colours and two greys sit round the rim: tap one to change the colour. Tap the big one to choose any exact colour with your phone's own picker. ‹ and › step through them, + adds a colour, − removes one, and Done saves. Colour 1 is the base.
- **Base pair:** every palette has a base pair, a dark and a light shade that suit each other. The first screen's circle takes the dark one, and the page and the big circle outside take the light one. Pastels uses Base blue and Base light blue, the defaults.
- **No repeated colours:** on any screen, no two marbles share a colour, and none takes the screen's own colour. A marble keeps its usual colour when it's free, otherwise it takes the next unused one.
- Open Color and Tailwind palettes and the old colour list screens are gone, replaced by these.

## v1.1.369 (2026-12-25)
The two fixed base colours now have the names: Base blue, #1C2840, and Base light blue, #C8D3EA (base_blue and base_light_blue in the shared settings file, BASE_BLUE and BASE_LIGHT_BLUE in the code). The history agrees: they are Deep Blue's dark and light shades from v1.0.134, and since v1.0.142 the Generate button has always been Base blue with Base light blue writing. Nothing changes on screen.

## v1.1.368 (2026-12-25)
The two base colours are now fixed in code, in the shared settings file, so the app and the puck use the same two and a palette of your own never changes them. Base dark is #1C2840 and base light is #C8D3EA, the dark and light Deep Blue from Apple's iPhone 17 Pro colours, picked in v1.0.134. The dark one is the Generate button and the first screen's circle. The light one is the page, the Generate button's writing and the big circle outside. Nothing changes on screen.

## v1.1.367 (2026-12-25)
Looser marbles:
- **They bounce apart:** when marbles hit each other they now keep some of their speed and spring apart, instead of sticking and moving as one lump.
- **A nudge when you come back:** going Back, each marble gets its own small random nudge, so they jostle, open small gaps and slide a little against each other before they settle.
- **Attraction setting:** Settings > Display > Attraction, 1 to 5, sets how hard gravity pulls them together. 3, the default, pulls with about two thirds of the old force, so they move more freely. 5 is a bit stronger than before. It is in the shared settings list for the puck.

## v1.1.366 (2026-12-25)
The big circle outside the blue one is now the app's own light blue, #C8D3EA, the colour of the page and the Generate button. Its soft sheen shows its edge.

## v1.1.365 (2026-12-25)
- **Sleep sounds you can pick:** Settings has a new Screensaver screen. It holds the Sleep sounds switch (moved from Display) and five kinds of sound: Soft breathing, Breathing with mm, Soft purr, Snore and Dreamy mix. Tap a kind to pick it and hear about 9 seconds of it. The one in use has a ring. Dreamy mix is the default: soft breathing with, now and then, a sigh, a lip smack, a sleepy giggle, a tiny yawn or a mumble. Nothing whistles or goes high. With the switch off he still sleeps, just quietly. Both settings are in the shared settings list for the puck.
- **No GitHub address on screen:** the About screen and the Verify it text no longer show it.

## v1.1.364 (2026-12-25)
- **Longer sleep:** with no touch he falls asleep after 30 seconds instead of 5. The screen dims 30 seconds after that, and goes dark a minute later. The timings are in the shared settings list, so the puck gets them too.
- **Nothing under the circle:** "Phrase to seed" is gone from under the first circle. Only the version in the corner stays.

## v1.1.363 (2026-12-25)
The version number in the corner is now its own small light label with navy letters, so it reads on any colour. It sits above everything, inside the phone's safe area so the bottom edge or the browser bar can't hide it, and fades while he sleeps.

## v1.1.362 (2026-12-25)
- **One circle outside:** when you zoom out past the blue circle, there is now just one more circle around it, ten times its size, and past that the page. The four stacked circles and the small circles beside them are gone.
- **Version you can read:** the version number in the corner has a light edge round its navy letters, so it stays readable on whatever is behind it.

## v1.1.361 (2026-12-25)
The shared settings list now also holds the puck's gliding friction for each Inertia level, so both builds read their Inertia feel from one place. Nothing changes in how the app looks or moves.

## v1.1.360 (2026-12-25)
- **No whistle:** the little whistle after each snore is gone, since it got annoying. The soft purring snore, the "hmm-mm" and the mumble stay until you pick new sleep sounds from three samples.
- **Version in the corner:** the version number now sits alone in the screen's bottom right corner, on every screen, as just the number (like 1.0.360). "Phrase to seed" stays under the first circle.

## v1.1.359 (2026-12-25)
Back is always in the same place. On every screen the Back marble sits at the bottom of the circle, in the middle, and the other marbles pile around it. Before, it dropped in last, so on a full screen like Settings it landed on top of the others. You can still drag it, and it slides back to its spot when you let go.

## v1.1.358 (2026-12-25)
He falls asleep before the screen dims. With no touch for 5 seconds the eyes close and the sleep sounds start, with the screen still bright. 5 seconds later the screen dims, and 10 seconds after that it goes dark. These are short timings for testing, kept in the shared settings list (new sleep_s, and dim_s and off_s now count from the step before), so the puck gets the same ones. Your phone's own dimming is set by the phone, not the page.

## v1.1.357 (2026-12-25)
- **Pinch a marble again:** two fingers that both start on the same marble make it bigger or smaller, as in v1.0.344. A pinch anywhere else zooms the view. A spread with your fingers around a marble that opens a screen, past about 1.6 times, opens that screen with the usual zoom. A pinch out on a screen past the first still goes Back.
- **First screen:** the "Phrase to seed" title and the line under it are gone from inside the circle, where the marbles covered them. The name shows under the circle, with the version.

## v1.1.356 (2026-12-25)
After zooming into a marble, its marbles no longer drop in from above. They were inside it all along, so each one pops out right where it rests, one after another, growing from nothing with a little bounce, and stays still. The first screen still drops its marbles in when the app opens.

## v1.1.355 (2026-12-25)
Sleeping is sweeter:
- **Eyes:** they fall asleep as on the puck. The lids close slowly over the eyes, and open quickly at the touch that wakes them. The sleepy curves and the z's are gone.
- **Sounds:** the breathing hiss is gone. Each breath is now a soft purring little snore in and a tiny whistle out, like a cartoon sleeper. Every third breath there is a contented "hmm-mm", and every fifth a sleepy mumble. They are plain tones made in the page, and a little louder than before.

## v1.1.354 (2026-12-25)
Scanning is part of the circle now. Scan watch key on the first screen, and Scan a QR code under I have a wallet, zoom into a Scan screen in that marble's colour, with the camera in a round window in its middle and a Back marble below. It reads any QR code into the phrase box, a watch key, BIP39 words or a private key, as the old scan sheet did. A code in several parts is read part by part, and the screen says how many parts it has. Once the code is read, the circle zooms back out and the wallet's cards open. The camera starts the moment the zoom ends and stops as you leave. As before, there is no Zoom button: the code is read as it is, and the lens buttons and the flip button sit inside the round window when the phone has them.

## v1.1.353 (2026-12-25)
The eyes fall asleep, with the puck's timings:
- **Asleep:** after 20 seconds with no touch, mouse or key, the screen dims, the eyes close into sleepy curves and little z's drift up from them. 40 seconds later the screen goes darker still, as the puck turns its screen off. Any touch, mouse move or key wakes them, and the touch that wakes them does nothing else.
- **Sleep sounds:** while asleep, soft sleeping sounds play: slow, gentle breaths in and out, now and then a sweet sleepy "mmm", and sometimes a little tossing and turning. They are made in the page with Web Audio, with no recordings, and stop the moment the eyes wake. A browser only plays sound after the first touch, so they start once you have tapped the page.
- **Settings:** Display has a new Sleep sounds marble, On by default. The timings and this setting are in the shared settings list with the puck's names: dim after 20 s, dark 40 s later.

## v1.1.352 (2026-12-25)
Same settings and defaults as the puck:
- **Display:** Settings now has a Display marble, as on the puck, holding Letters, Inertia and Double-tap zoom. Tap one to change it; its choice shows under its name.
- **Letters:** Normal or Capitals, Normal by default. The choice is saved under the puck's setting name, so a phone that had Capitals turned on in v1.0.340 starts over in Normal.
- **Inertia:** 1 (short) to 5 (long), 3 by default, as on the puck. It sets how long a thrown marble slides along the rim, using the puck's own slowing-down numbers.
- **One list for both:** the settings and their defaults are in one file, shared/settings.js, that the app reads and the puck's build can read too, so one change updates both.

## v1.1.351 (2026-12-25)
For now the version shows again on the first screen, just below the blue circle, so it is in view at the normal zoom. It moves with the circle when you zoom, and it is still in Settings > About.

## v1.1.350 (2026-12-25)
Every marble can fly up past the rim again, and they all behave the same. Since v1.0.345 the rim held a marble all the way round only once it had been inside, so a marble's first throw could go out over the top while later ones bounced back. Now the top of the circle is open for every marble every time: throw one up and it flies as high as the throw takes it, so you can zoom out and watch, then gravity brings it back down into the circle. Below the top, the rim holds every marble the same way.

## v1.1.349 (2026-12-25)
You stay inside the marble you zoomed into:
- **The real screen around you:** a screen is now drawn inside the real screen it came from. After zooming into Create a wallet, the blue first screen and its other marbles are still around the Create a wallet circle, just bigger, so the zoom ends exactly where it was heading and the new marbles simply drop in. This goes all the way up: a screen two levels in sits inside the one before, which sits inside the first.
- **A few fixed circles outside:** the endless circles are replaced by four fixed circles around the first screen, each always the same colour, from pink to blue to green to lavender, with two marbles beside each. They show at any zoom, so the colour around the blue circle no longer changes as you zoom out. Zooming out stops once the last circle fits on the screen.

## v1.1.348 (2026-12-25)
One zoom for everything. Every way in and out of a screen is now the same camera zoom:
- **Into a screen:** tap a marble, double tap it, or spread two fingers on it. A spread follows your fingers, so the view zooms into the marble as you open them. Let go past about a third of the way and the screen opens; let go before that and it springs back.
- **Out of a screen:** tap Back, pinch the circle smaller than 80% and let go, or tap once with two fingers. Each zooms back out onto the marble the screen came from, and a pinch carries on from wherever your fingers left the circle. A smaller pinch springs back to normal size.
- **On the first screen:** pinching or a two-finger tap still zooms out through the circles inside circles, and a double tap on empty space still zooms in by your Double-tap zoom step.
- Marbles that do something rather than open a screen, like Scan watch key, still change size when you pinch them.

## v1.1.347 (2026-12-25)
- **Fixed: the circle didn't know the screen's size in v1.0.346.** A code comment ran into the line that reads the screen's width and height, so the circle and its marbles were drawn at no size. It is back to the right size.
- **Thrown marbles fly in arcs:** a marble you throw keeps its sideways speed under full gravity, with almost no air drag, so it follows a curve like a real ball. For a moment after the throw it slides along the rim with little friction, and it bounces off the rim with a little more energy than a resting marble.
- **Marbles settle quickly:** each marble sitting on the rim or the pile comes to rest within about two and a half seconds of being dropped or thrown, then stays put until something hits it. A marble in the air is never slowed this way.

## v1.1.346 (2026-12-25)
The zoom into a screen is fast and light, and Colors is now in the circle:
- **Fast zoom:** opening a screen and going Back now take about a third of a second, down from over half a second. The zoom runs on real time, so a slow frame can't stretch it out the way it stretched to 10 or 20 seconds before. A tap opens a marble after 0.25 seconds, down from 0.3.
- **Light frames:** while the view zooms or you pinch, the soft shadows under the circle and the marbles are not drawn, since a blurred shadow under a circle many times the screen's size was the heaviest part of each frame. The hidden keyboard buttons only move when a marble really moves, and the drawing is at most twice the screen's pixel size.
- **Colors:** each palette pair is a marble in its own colours. Tap one to open it as a circle in that colour, with Card color and Writing color marbles that open the colour picker, the contrast for QR codes, and Remove. The Colors screen also has Use these colors, Add a color, Make a palette and Default colors.
- **Make a palette:** it shows seven pairs as small marbles, with a marble to switch between Open Color and Tailwind, Another one, and Use this palette.

## v1.1.345 (2026-12-25)
Three changes:
- **Opening a screen is a camera zoom:** tapping a marble now zooms the whole view in, centred on that marble, so the big circle and the other marbles grow too and slide off the edges, until the marble is the next screen's circle. Its name fades on the way, then the new screen's marbles drop in. Back zooms out the same way, onto the marble it came from, whose name comes back.
- **Thrown marbles come back:** once a marble is inside the circle, the rim holds it all the way round, so a hard throw bounces off the rim instead of flying away. Marbles still drop in from above when a screen opens.
- **No version line over the circle:** the version shows only in Settings > About.

## v1.1.344 (2026-12-25)
Pinch, double tap and circles inside circles:
- **Pinch to zoom:** two fingers on the big circle, or on the space around it, zoom the whole circle about the middle of the screen, from 3 times as big down to as small as you like. On a computer, a trackpad pinch or Ctrl and the mouse wheel do the same.
- **Circles inside circles:** zoomed out, the big circle turns out to sit a little below the middle of a bigger circle, beside two other marbles, and that circle sits inside a bigger one, and so on without end.
- **Pinch a marble:** two fingers on a marble make it bigger or smaller, from small up to most of the big circle, even past its edge. A two-finger touch never presses or drags a marble.
- **Double tap:** a quick double tap anywhere zooms in by a step, 30% unless you choose otherwise. At the largest zoom, a double tap goes back to normal. A double tap on a marble zooms and doesn't press it, so a single tap now presses a marble after a short pause of 0.3 seconds.
- **Settings:** a new Double-tap zoom marble steps through +10%, +20%, +30%, +50%, +100% and +200%, saved on this device. Settings opens a little bigger to make room.
- **Start size:** the first screen opens at about 110% of a phone's width, down from 120%.

## v1.1.343 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- Puck: thrown marbles glide further, with a Display > Inertia setting.

## v1.1.342 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- Puck: Sing, a microphone game where your voice flies a marble through gates.

## v1.1.341 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- Puck: normal-case marble words with a Letters setting, sleepy eyes, and every download listed on the update page.

## v1.1.340 (2026-12-25)
Marble names are back in normal case, like "Create a wallet", at the same bigger size. A new Capitals marble in Settings switches them to capitals and back; it shows On or Off under its name, and the choice is saved on this device. Screen titles stay as they were.

## v1.1.339 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- Puck: a touch stops moving marbles where they are.

## v1.1.338 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- Puck: tapped marbles zoom in, marbles settle and float calmly, new USB update page at esp32/flash/.

## v1.1.337 (2026-12-25)
A marble you tap now really grows into its screen. It moves to the middle of the screen while it grows, until it is exactly the size of the next screen's circle, and its name fades as it grows. The new screen keeps that marble's colour: "I have a wallet" opens a lavender circle with dark lavender text, and its marbles drop in. Back does the opposite: the circle shrinks back into the same marble, in its old place, and the marble's name comes back, with the other marbles still where you left them. The first screen stays navy, and a marble never takes the colour of the screen it sits on.

The marbles are also always at rest within about two seconds of a screen opening, so you never wait for them to settle. A marble you have just flung still glides first.

## v1.1.336 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- Puck: makes the same new poem as the app, and thrown marbles glide like air-hockey pucks.

## v1.1.335 (2026-12-25)
Marbles you drag now glide on after you let go, like pucks on an air hockey table. The marble keeps the speed your finger had in the last tenth of a second, slides on with little friction for about half a second to a second depending on how fast it was going, and bounces off the rim and the other marbles on the way, then gravity takes it back to the pile. A finger that stops before lifting leaves the marble where it is, and a quick tap still presses it. Also fixed: two code comments named the bigger poem lists v1.0.333, which shipped as v1.0.334.

## v1.1.334 (2026-12-25)
Poems need far fewer words. Each line is still a real sentence and each pair still rhymes, but the words come from much bigger lists, so each word carries more of the wallet's strength:
- **Things:** 858 things in 217 rhyme families, up from 681. Each is said as a plural, "shiny boats" and "sleepy goats", so a line needs no "a" or "an", and the pair still rhymes.
- **Describing words:** 337 to pick from, up from 116, plus the 12 simple colours. A thing takes one describing word, two, or one and a colour, with the colour last: "fluffy red coats".
- **Actions:** 217 gentle actions that suit a thing or an animal alike, up from 50: "polishes", "photographs", "tickles".
- **Shorter lines:** only the first line may open with a time phrase like "on Monday".

A 12-word poem now has about 26 words, down from about 39, and a 24-word poem about 52, down from about 80. The words were found with WordNet, the CMU Pronouncing Dictionary and word frequencies, then read by hand: plain, family-friendly, spelled only one way, no sound-alikes, and no unkind or rough words. Like the rhymes, words from these lists may be BIP39 words without using up the poem's BIP39 limit, and with "Leave them out" every word made from a BIP39 word is left out. A poem's seed comes only from its text, so every poem made before still opens the same wallet. The lists are in dictionaries/poem-words.js, and the tools that made them in phrase-to-seed-tools/bigdict.

Five 12-word samples:

- The gerbil notices delighted blue willows  When it shepherds gummy pink grottos  With its tutor it rows steady milky dams  And it looks at tranquil brown hams
- With her teammate Paula shepherds magnificent black posters  Just as she whistles petite toasters  She celebrates magnetic white hedges  And as her grandfather explores scattered red wedges
- In the kitchen the bumblebee locates refreshing trampolines  And so it inspects triumphant lacy tangerines  It watches sandy black stilts  But its grandma herds petite kilts
- With its piano teacher the cow brightens pristine prunes  And as it sculpts gooey rounded pontoons  It herds woody pink pistachios  While it hugs portable neat photos
- The eagle combs gracious gigantic libraries  While it charts dashing yellow peas  It inspects frosty orange gazelles  And as it splashes striped rustic hotels

Five 24-word samples:

- With its babysitter the frog explores beaming slippery alleyways  So it saddles milky crumpled speedways  It adores dainty courtyards  But as its teammate stamps talented silver backyards  It jokes about luxurious chins  And next it admires steamy orange mandolins  It whistles friendly cuddly canteens  And as its grandma sews knotted pink tangerines
- On the bus Mia helps youthful heavenly alligators  Till her mother wakes rounded purple gators  With her teacher she plants ruffled elastic rats  And as she thinks of painless brown tomcats  She delights portable white periscopes  But she tucks wacky red microscopes  She entertains big peacocks  So she weaves crystalline choppy socks
- In spring with its stepmother the parrot shows relaxed minivans  While it taps grassy pink sedans  With its teacher it sculpts cheerful periscopes  But it traces windy blue soaps  It examines classic silver hollies  Till it nudges angelic handy collies  It meets charming groovy pugs  And its godfather knits nutty stunning rugs
- By the sea the ram writes about spacious green sacks  And yet it coaxes blond red lilacs  It sorts lovely silver cornets  As its grandma washes soaring baguettes  It scouts foggy vibrant telephones  While it whispers about stunning trombones  It stamps busy rustic dams  Just as it whistles cracked blue clams
- In March with its grandmother the frog grooms glowing red cones  So it smells shiny wishbones  It treasures gooey puffy cranberries  And it cheers for dusty wooded cherries  It traces waterproof sturdy matches  But its playmate chooses lukewarm fragrant patches  It chases compact handsets  And as its godmother pats tender orange clarinets

## v1.1.333 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: the eyes follow a finger and stay round when they blink.

## v1.1.332 (2026-12-25)
The eyes on the circle's first screen follow you. On a computer they look at the mouse wherever it is, and go back to looking around a few seconds after it stops or leaves the window. On a phone they look at your finger while it touches the screen, so a marble you drag is followed, and they look around again when you let go. Each eye is now always a true circle: a blink is a lid that slides down inside the eye instead of squashing it, and the pupil keeps a margin inside the white.

## v1.1.331 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: splash flows into Home, marble screensaver, grow-to-fill, growing Done dome, looking eyes, 7:1 coin marbles, more Back buttons.

## v1.1.330 (2026-12-25)
The eyes at the top of the circle's first screen look around: every second or few they glance somewhere new, often at one of the marbles, they follow a marble while you drag it, and they blink now and then. With reduced motion turned on they stay still.

## v1.1.329 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: the late notes (side domes, right-side letters, eyes mark, About, Security, high-contrast coins, game long press). Details in esp32/CHANGELOG.md.

## v1.1.328 (2026-12-24)
The link preview picture is in the circle look: the title and tagline on the left, and on the right the app's first screen, the navy circle with two eyes at the top and the four marbles. Its address now ends in ?v=24, so WhatsApp and others fetch the new picture.

## v1.1.327 (2026-12-24)
The circle app follows the puck more closely, from the newest notes.

- Settings, as on the puck. The first screen is Create a wallet, I have a wallet, Scan watch key and Settings; Colors moved from the first screen into Settings. Settings also holds Offline copy (download for offline use), Sound test, Phrase or seed?, Why it is safe, Verify it, About (the version and where the code is) and Classic view, which moved here from under the circle.
- A marble that opens another screen grows until it fills the screen, then the next screen comes in its color and fades to the circle.
- Marbles drop about twice as fast, like the puck's.
- Bigger text: titles, notes and marble labels are larger, and marble labels are in capitals.
- Two eyes at the top of the first screen, looking up to the left.
- Poem lines: a line that fits stays on one line; one that doesn't is split into parts of about equal length, and poem lines have a bigger gap between them than the parts of one line. The same balanced split is on the classic poem card.
- Either/or choices work like the iOS camera zoom picker: no frame, the other option plain, the chosen one in a soft gray round mark. That covers the payment speed, Make a palette's Open Color or Tailwind, and the other two-way choices in the sheets.

## v1.1.326 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: microphone picker without the frame, a gray circle on the chosen one, like the iOS camera zoom picker.

## v1.1.325 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: letters on a quarter arc at the left edge instead of the full ring.

## v1.1.324 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: Home mark back to option 4 as drawn (hole near the top).

## v1.1.323 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: change a poem word by tapping it; coin marbles without the white ring, logos in a matched colour.

## v1.1.322 (2026-12-24)
With a keyboard, the first marble of each new circle screen takes the focus, so Enter, Tab and Escape carry on from screen to screen without reaching for the mouse.

Samples, 12 words:
- At dawn Michael sketches a shiny careful golden plank  But his teacher finds a sleepy bashful spotted bank  On Thursday he hopes for a windy purple rope  But as his nanny picks a striped telescope
- The heron points at a snazzy maple  Just as its grandmother looks for a dainty rosy purple staple  In June with its grandfather it sketches a chilly chatty snug white daffodil  And so it looks at a spotted hill
- In the garden Alice dreams of a jazzy icy spotted note  And yet she picks a fair red coat  At supper she hugs a purple yak  As her grandpa watches a sparkly snug jumpy striped tack
- With his classmate Vincent watches a dainty striped rod  And now he notices a glittery curly jazzy white cod  At dusk he describes a sparkly purple foil  And so his grandmother wishes for a chatty red gargoyle
- The reindeer watches a sparkly new starry silver pump  And as its teammate sketches a groovy nifty purple bump  By noon it sees a painted white pie  And so it meets a red tie

Samples, 24 words:
- On Wednesday the kingfisher notices a frosty drawer  And now it sees a daring glittery white boar  At supper it pictures a nifty snazzy purple fin  So it admires a fair golden tin  On Friday it searches for a polished shiny spotted bay  And yet it hugs a wobbly quiet glossy red bouquet  On Tuesday it meets a cloudy rosy tender striped stall  But as it wishes for a toasty mighty purple wall
- Cheers for Jane  And her noble orange plane  Yesterday she loves a nimble golden soup  But her schoolmate imagines a frosty wiggly red hoop  In the evening she sings of a twinkly striped swing  As she wants a bashful spotted king  On Saturday she hugs a cheerful fluffy snowy white shark  And yet she meets a fuzzy bark  At last with her playmate she thinks of a squeaky purple baboon  And so she visits a sturdy glowing big spotted balloon
- Here comes Ted  Who wants a dainty thread  Today he names a patient white brook  And yet he describes a curly careful golden cook  In the woods he meets a friendly big purple shawl  But he likes a wavy mighty red wall  On Friday he sings of a glossy lagoon  And as he thinks of a toasty fuzzy spotted balloon  On Thursday with his nanny he counts a sleek groovy striped arm  But as he paints a sparkly golden alarm
- One day Toby shows us a dashing shiny striped tug  So he laughs at a lovely chilly icy golden rug  In the evening he waits for a zippy faithful spotted gnome  While his nanny discovers a playful squeaky tender white velodrome  On Monday with his schoolmate he draws a glowing red rhino  As he smiles at a nifty peppy purple indigo  On Tuesday he picks a quiet striped den  But as he hopes for a bumpy wren
- Last week the kitten visits a playful chilly brave striped ham  And as its godfather counts a curly purple dam  In July it cheers for a tall squeaky jazzy spotted lake  So its babysitter waves at a fair misty red bake  On Sunday with its auntie it spots a white sill  And it sees a chatty starry golden quill  In May it paints a spotted pocket  Till it notices a lively painted spotted rocket

## v1.1.321 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: Home mark option 4, symmetric; coin logos on the Addresses and Choose coins marbles.

## v1.1.320 (2026-12-24)
The circle's marbles come to rest. Before, a pile kept creeping a few pixels back and forth; now marbles that rest against the rim or each other lose speed and stop within a few seconds.

Samples, 12 words:
- With his godfather Ted imagines a smooth quiet striped flat  And as he visits a faithful spotted mat  In May with his grandma he sees a jazzy white lake  But as he remembers a jumpy snazzy red quake
- In autumn Anna smiles at a snazzy fair red crumb  So she sketches a fuzzy bashful striped plum  At last she spots a cheerful golden track  And so her teammate loves a glowing yak
- Charlie whispers about a jazzy purple hook  But he follows a nifty wavy neat striped brook  On the porch he sees a cloudy red coop  And yet his nanny praises a fair tender golden hoop
- The crab finds a clever rosy fair white coat  And so its teammate praises a cheeky wiggly golden note  In July it waits for a polished purple hat  While it searches for a cloudy striped rat
- Jessica hugs a wide snazzy white rock  So her teacher follows a tidy rainy golden wok  Yesterday she picks a jolly red soup  And she pictures a polished wiggly spotted hoop

Samples, 24 words:
- With its grandmother the lion describes a sweet jazzy white table  While it hugs a sturdy fair painted red cable  On Friday with its godfather it wishes for a lovely neat shiny purple brake  But as it discovers a snowy glossy golden snake  In June with its grandma it visits a twinkly spotted sign  As it hopes for a glittery valentine  At noon it spots a sparkly shaggy striped plug  And yet it dreams of a lively white rug
- With her godfather Tina notices a wiggly glittery misty green bake  When she likes a fair wavy spotted brake  On Saturday she counts a wobbly purple avenue  Till her babysitter visits a mighty big bouncy golden pew  Last week with her teammate she points at a lively chirpy sleepy striped balloon  And so she sees a red baboon  At dusk with her godmother she waves at a sturdy white soap  As she discovers a striped telescope
- At the fair with his nanny Charlie searches for a snazzy clean spotted indigo  While he smiles at a small golden crow  On Friday he counts a striped avenue  Till his tutor spots a windy fuzzy red statue  On Saturday he sketches a cheerful tidy snug white slider  So his grandmother finds a squeaky purple spider  On the porch he hugs a sleek careful white block  And as his teacher watches a rosy rainy striped peacock
- Before bed Julian finds an icy silver seed  While he sketches a sleek misty white steed  At the fair he discovers a purple gate  But his playmate searches for a bashful chirpy spotted crate  On Thursday with his godmother he pictures a breezy gull  As he paints a rosy shaggy zippy red hull  On Monday he hopes for a rainy lively fuzzy striped buffalo  But as his auntie likes a cheeky indigo
- With its schoolmate the firefly hears about a comfy rosy purple valentine  And as it looks for a playful brave spotted sign  At the fair with its babysitter it points at a dreamy snug white chime  But it wants a jazzy peppy red lime  At noon with its stepmother it laughs at a wobbly groovy golden map  And yet it meets a wiggly striped tap  In May it searches for a sleepy starry cheerful spotted radiator  As it watches a fuzzy red elevator

## v1.1.319 (2026-12-24)
While the circle is open, the cards page under it is out of reach for Tab and screen readers, so a keyboard goes straight to the marbles.

Samples, 12 words:
- The kingfisher watches a sturdy hungry sparkly purple fin  As it dreams of a wobbly painted red mandolin  Yesterday it counts a chatty spotted clay  And yet its stepfather describes a nimble cafe
- In June with his piano teacher Thomas looks for a new tall golden sedan  And so he loves a rainy spotted pan  On Tuesday he smiles at a polished rosy red note  So his godmother discovers a purple boat
- The koala smiles at a snowy yellow shrub  As its grandmother loves a sparkly sleek red tub  At the fair with its babysitter it laughs at a chirpy striped hoop  And yet it hugs a bumpy jolly golden scoop
- On Tuesday with its uncle the sparrow watches a dashing purple cyclone  While it shows us a windy chilly quiet spotted cone  On Monday it sketches a tender golden path  And as it greets a peppy red bath
- In spring the walrus likes a groovy snowy snug golden zoo  So it greets a spotted glue  At supper with its nanny it hugs a bumpy gutter  As it looks for a bashful cheerful striped butter

Samples, 24 words:
- In the snow with her piano teacher Ella spots a tall citadel  While she smiles at a jumpy glowing purple gazelle  On the porch she dreams of a peppy wavy red saute  And as she points at a snug white cafe  Yesterday she likes a sleepy jazzy cloudy golden shield  Till her teammate counts a cheerful lively new striped field  On Thursday she notices a breezy spotted banjo  So her teacher looks at a zippy dainty spotted meadow
- At home with her godmother Emma looks at a long white thermostat  While she hugs a cheerful cheeky golden hat  On Sunday she paints a chatty mighty purple baboon  And so she remembers a nifty snug red balloon  In July she looks for a wobbly dinosaur  But as her babysitter discovers a groovy striped oar  In May she greets a faithful wiggly spotted ram  As her grandma imagines a glittery fair misty white lamb
- Vera pictures a fuzzy striped bouquet  And next she looks at a twinkly jay  In April she waves at a sturdy wobbly red loom  And as her grandma points at a playful fair golden broom  At noon she picks a friendly snazzy spotted pocket  But as her teammate remembers a cheeky white socket  On Thursday she shows us a shiny icy lovely purple avenue  And she sketches a careful jazzy chatty striped zoo
- On Tuesday the robin wishes for a calm pink farm  But it waves at a toasty wobbly jolly spotted arm  On the porch it names a snowy telescope  And its schoolmate pictures a squeaky white rope  In the evening it likes a lively friendly dreamy golden sink  And so its grandpa greets a starry shaggy red pink  At the fair it remembers a purple rhino  Till it smiles at a comfy bashful icy striped meadow
- Look out for Ted  And his magic yellow shed  At last with his grandmother he finds a glowing striped submarine  But he waves at a windy purple trampoline  In June with his teammate he describes a sturdy spotted noodle  And yet he names a wobbly rosy sleek red poodle  At noon he dreams of a sparkly jumpy chatty white stripe  And so he praises a snug nimble golden pipe  At dusk with his classmate he likes a shaggy red lane  Till he spots a dainty chain

## v1.1.318 (2026-12-24)
The app opens in the puck's circle style.

- One big navy circle, wider than the phone, with only its top and bottom curves showing. It zooms in from the back when the app opens, then the marbles drop in. Marbles roll and can be dragged; a quick tap presses one.
- Each screen has its own zoom: about 120% of the screen width for a few choices, up to 200% when a screen needs room, such as typing your own words. The circle eases from one size to the next.
- Screens: the first screen (Create a wallet, I have a wallet, Scan watch key, Colors); Create a wallet (Any text, a poem or your own words; Mnemonic phrase); Any text (Make a poem, Type my own); the poem (Use this poem, Another poem, Change a word); typing your words; Mnemonic phrase (12 or 24 words, then Use these words or New words); I have a wallet (Type my words, Scan a QR code).
- The round arrow marble goes back exactly one screen. Escape does the same on a computer.
- When a wallet is open, the first screen offers Your wallet, and starting another one asks first, with the same warning as the X on the poem card.
- Use this poem, Use these words and a scan lead to the cards page as before, with everything it had. A round button at its bottom right comes back to the circle. Classic view, under the circle, opens the cards page and keeps it as the start page on this device until the round button is tapped.
- The marbles take their colors from the palette in Colors, and every marble is also a real button for keyboards and screen readers.

Samples, 12 words:
- On Monday with its teacher the zebra sketches a snowy cheerful spotted tiramisu  And as it points at a cheeky zoo  On the porch it greets a shiny oar  So its teammate wishes for a sleepy neat golden boar
- Cheers for Paul  With a golden mall  On the stairs with his nanny he hopes for a glowing stage  And so he visits a nifty icy red page  On Monday he notices a starry purple clay  Till he looks for a painted jay
- Leo likes a new small spotted club  While his stepfather wishes for a shiny bouncy striped sub  In June he remembers a jumpy zippy golden catamaran  Till he greets a lovely purple sedan
- At lunch with her grandfather Emily dreams of a chilly mighty white telephone  And yet she wishes for a wavy bumpy polished striped scone  On the porch she sees a red rice  And she waits for a sparkly slice
- The raccoon hugs a mighty friendly golden vest  Till its schoolmate thinks of a white chest  On Tuesday it paints a sturdy purple stamp  And so its teammate admires a frosty dreamy wobbly red camp

Samples, 24 words:
- A rhyme for Ted  Who counts a glossy tall cloudy spotted sled  At home he wants a sunny white ski  While his teammate sketches a lively striped bee  At dusk he points at a tidy golden glue  And as he pictures a squeaky red avenue  On Saturday he visits a zippy purple nook  So his grandpa follows a chatty book  In the woods with his godfather he waits for a rosy golden moose  And he imagines a groovy fair purple goose
- Under the stars with its auntie the turtle visits a careful big striped latch  So it finds a rainy spotted patch  On the porch it sings of a bashful mole  While its grandma waits for a twinkly purple bowl  On Tuesday it hugs a curly jumpy white magazine  But as it shows us a shaggy shiny red canteen  On Wednesday it describes a neat faithful groovy golden cyclone  And so its grandfather meets a jazzy tidy zippy purple cone
- Cheers for Jane  And her clean brown crane  At supper she points at a peppy nimble red noodle  But she sketches a curly breezy big purple doodle  In July she picks a tidy wiggly jazzy golden magazine  And yet she spots a spotted queen  On Wednesday with her nanny she draws a sparkly buffalo  But as she looks for a wobbly striped banjo  In the evening with her godmother she dreams of a white pea  Till she notices a groovy snazzy striped pony
- Cheers for Sam  Who meets a little small polished golden tram  On Thursday he spots a shiny lively groovy white torch  As he waves at a glossy purple porch  On Monday he wants a dashing careful striped ball  And as he searches for a jazzy red wall  At last he draws a mighty cheerful spotted dot  And his godmother smiles at a shaggy yacht  Yesterday he describes a purple ship  But his tutor paints a golden drip
- Before bed the stork loves a white rock  While its big sister meets a peppy mighty striped block  On Saturday it looks at a sleek tidy tender spotted dingo  Till it remembers a new golden flamingo  On Sunday it waits for a misty balloon  And as its classmate admires a groovy snug chirpy red baboon  In the woods it wants a snazzy breezy starry purple centaur  And yet it counts a neat oar

## v1.0.317 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: the watch key screen says In the cards app, tap Scan watch key.

## v1.0.316 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: the board notes on v1.0.312 (rotation, screensaver, Home mark, Any text typing, coin marbles, live listening wave). Details in esp32/CHANGELOG.md.

## v1.0.315 (2026-12-24)
The first screen has a Scan watch key link, because the phone's own camera app can't read the puck's watch key.

- Under Create a wallet and I have a wallet, a third link, Scan watch key, opens this app's scanner. It reads a watch key, a BIP39 mnemonic or a private key into the phrase box, the same as the scan icon at the top right.
- The steps for the puck and for the old phone now say to tap Scan watch key in this app, and that the camera app can't read it.

Samples, 12 words:
- On Friday the pig cheers for a chilly golden canary  So its grandfather praises a shaggy fair purple fairy  At the fair with its grandma it finds a curly white tram  And so it likes a rainy bumpy spotted dam
- Daniel whispers about a shaggy wobbly mighty red sign  Till his auntie hopes for a purple shrine  At noon with his teacher he names a snug peppy white rocket  So he discovers a quiet striped pocket
- In the rain Nina describes a nimble cane  And yet she waves at a cheerful dashing mighty striped lane  On Sunday with her classmate she wants a rainy purple mule  But as she draws a tall white pool
- Last night with his grandpa Michael sketches an icy lively spotted pew  And yet he discovers a cheerful avenue  Yesterday he laughs at a new hoop  And as he wishes for a breezy nimble white coop
- On the way the woodpecker describes a striped cocoon  As it draws a bumpy groovy tender spotted balloon  In the evening it imagines a misty cloudy white clay  And as its teammate picks a tidy red bay

Samples, 24 words:
- By noon with its nanny the bumblebee reads about a slow wiggly zippy striped goat  But as it follows a nimble nifty chilly purple throat  At the fair it waves at a rosy coil  But its auntie paints a careful white foil  In June it names a polished friendly spotted reef  As it watches a jazzy leaf  On Tuesday it wishes for a wobbly red submarine  Till it meets a painted dainty lovely golden machine
- The lion notices a spotted stamp  So its stepmother counts a fluffy sunny sleepy red ramp  At last it describes a jumpy purple armadillo  Till it pictures a snowy chilly golden pillow  In June with its stepfather it searches for a glowing fair white bowl  While it spots a new rosy curly striped foal  Yesterday it watches a twinkly mighty white tiramisu  And its nanny waits for a chirpy breezy white cashew
- Hooray for Jane  And her shiny silver plane  On the train she watches a chatty groovy white parachute  But as she sees a faithful spotted newt  On Saturday she draws a wobbly tall golden canteen  So she praises a snug frosty striped bean  Yesterday she looks at a snazzy red sand  Till her godmother thinks of a tender purple hand  By noon she searches for a quiet spotted gong  As she hopes for a glossy icy breezy striped song
- Here is Sam  With a noble wild zippy red lamb  Yesterday he follows a groovy playful golden giraffe  And so he greets a purple calf  In the evening with his stepmother he sketches a tidy chilly wobbly white tavern  But as he watches a curly breezy spotted cavern  On Friday he laughs at a snazzy striped truck  And his auntie wants a purple duck  On Monday with his grandfather he searches for a dreamy spotted snail  Till he admires a snug striped trail
- At dusk the meerkat laughs at a clever striped peach  And next its teammate watches a snowy chatty spotted beach  In June it looks at an icy tender golden skunk  As its grandma paints a misty neat red trunk  On Monday it waits for a careful purple chime  Till it imagines a toasty white dime  In July it cheers for a bashful playful big red lagoon  And so its grandpa praises a squeaky rosy striped cartoon

## v1.0.314 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: Update software moved from Home into Settings. Details in esp32/CHANGELOG.md.

## v1.0.313 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: edge domes on code screens, dropping in as big circles. Details in esp32/CHANGELOG.md.

## v1.0.312 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: two-choice buttons drop in like marbles, main one bigger. Details in esp32/CHANGELOG.md.

## v1.0.311 (2026-12-24)
The line under the poem that says any word can be changed now lines up with the poem on the left, pencil first, instead of sitting centered with the pencil off to the side.

Samples, 12 words:
- The ferret likes a nifty tack  Till its piano teacher looks at a cheerful careful dashing purple lilac  Last week with its stepfather it follows a starry striped pet  But it names a sturdy golden baguette
- Last week with its grandfather the fox looks for a frosty striped mole  And yet it counts a windy red bowl  On Monday it loves a dainty chirpy wavy spotted keg  And its godfather dreams of a squeaky peg
- In summer the heron wants a rosy purple saw  And it finds a lovely spotted paw  Yesterday it sings of a friendly jazzy sleek red costume  So it smiles at a rainy quiet golden loom
- A rhyme for Sam  With a bright yam  On Friday he visits a dreamy purple snake  Till his godfather looks for a golden brake  In June he points at a tidy red chandelier  While he remembers a misty chatty white gear
- At the zoo with his stepfather Kevin sketches a friendly striped grill  And yet he thinks of a chilly cheeky golden daffodil  By noon he laughs at a sleek new spotted vest  So he admires a windy white crest

Samples, 24 words:
- The hamster talks about a shaggy comfy purple stall  And so its teammate laughs at a golden wall  In the evening it watches a playful toasty wavy spotted trailer  And as it waits for a zippy new sparkly striped sailor  In July it praises a squeaky dreamy red sheet  Till its grandmother cheers for a windy fair white treat  Last week it shows us a snug spotted mistletoe  And its stepmother follows a cheerful rainy purple crow
- With its cousin the butterfly dreams of a peppy jolly purple sable  And now it hopes for a glowing spotted gable  In the woods with its teacher it admires a neat breezy golden bump  So it sketches a snug quiet striped stump  In May it likes a nimble red pony  And its playmate wishes for a rainy curly wavy white pea  On Sunday it meets a polished white shower  While it greets a fair playful spotted tower
- Look out for Jane  And her yellow cane  At the library she sings of a sleek red avenue  While her grandpa waits for a fair striped statue  By noon she dreams of a lovely peppy white calico  Till her nanny points at a sleepy spotted indigo  On Saturday she hopes for a shaggy chatty golden bean  And as her auntie finds a fluffy tender purple canteen  In the evening she imagines a breezy purple church  As her playmate notices a big frosty golden birch
- Arthur praises a bashful purple path  And his schoolmate hears about a twinkly eager tidy golden bath  On Monday with his grandfather he draws an icy striped lilac  So he searches for a glittery dashing red tack  In the evening he spots a friendly moat  As his auntie discovers a dreamy white boat  On Friday with his nanny he dreams of a windy sleepy fluffy spotted tower  Till he waits for a frosty neat red shower
- Here is Sam  And his calm golden dam  In the kitchen he paints a playful yak  And so he wants a sleepy twinkly red track  In June with his godmother he discovers a nimble striped eel  While he likes a bouncy nifty white keel  At supper he praises a dashing friendly purple comb  And as his teacher follows a big dome  On Monday he loves a quiet rhino  But as he sings of a rosy tidy fluffy spotted meadow

## v1.0.310 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: clearer words for a seed that is never saved. Details in esp32/CHANGELOG.md.

## v1.0.309 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: wider poem lines, Back on the poem and fingerprint screens, the slow step explained. Details in esp32/CHANGELOG.md.

## v1.0.308 (2026-12-24)
The poem card now says that any word can be changed.

- Under a generated poem, a line with a pencil says: "Tap the poem to change any word you like. A changed poem makes a different seed, so write down the poem as it ends up." Tapping the line opens the poem for editing, the same as tapping the poem.
- Once a word or sign is changed, the line says: "You changed the poem, so this is a different seed. Write down the poem as it is now." Capitals and line breaks don't change the seed, so they don't count as a change.
- The line is in the card's own writing color, and it isn't printed. Pasting other text over the poem no longer counts as an edit of it.

Samples, 12 words:
- With its grandma the sparrow picks a nimble boot  When it sees a polished red parachute  On Saturday it spots a rosy windy striped motel  And yet its babysitter praises a starry snazzy golden well
- With her stepmother Susan finds a wild purple buffalo  And yet she praises a shaggy starry misty golden gizmo  By noon with her teacher she describes a sleek glue  As she cheers for a wavy white avenue
- In the evening with its grandma the pony finds a tender frosty purple possum  And yet it names a breezy dainty white blossom  In the woods it follows a sparkly golden clarinet  And its playmate admires a starry red pet
- With its stepmother the turtle finds a sleepy glossy red shrine  As it points at a peppy snowy faithful purple twine  In July it remembers a glowing striped reef  But its auntie wishes for a spotted leaf
- Irene wishes for a tender warm red seat  And her babysitter follows a windy chatty golden sheet  At last she admires a starry spotted moon  As her godfather cheers for a dainty balloon

Samples, 24 words:
- The cow admires a sparkly drake  And yet its teacher hears about a bumpy misty orange cake  On Saturday with its playmate it pictures a twinkly jumpy golden wren  And it notices a nifty cheeky shiny spotted den  At dusk it hugs a purple bell  But its grandfather sees a fair white citadel  On Wednesday with its auntie it waves at a bouncy snowy striped sycamore  And as it likes a cloudy curly tender red centaur
- Here comes Paul  With a faithful huge green hall  At the fair he draws a twinkly friendly red throat  So he loves a cloudy striped boat  At noon with his playmate he counts a fuzzy golden peel  But he points at a white meal  On Friday he sings of a new mighty purple antelope  While his classmate greets a nimble spotted slope  At supper he shows us a careful sturdy neat purple door  And as he laughs at a zippy icy red shore
- Hooray for Sam  Who sees a spotted dam  In April he searches for a huge icy red cart  But as his nanny hugs a snug white tart  Last week with his teammate he paints a windy tidy purple dawn  And so he waits for a shaggy striped prawn  At supper he finds a wavy neat golden pet  And as his stepfather picks a chilly cheeky purple clarinet  In May he visits a nimble striped knob  Till he looks for a fluffy striped cob
- Later with its nanny the kangaroo likes a wobbly glittery quiet golden park  As it counts a white shark  On Wednesday it wants a rainy tender jazzy red spade  And yet it remembers a rosy peppy purple shade  In the evening it paints a shaggy striped pill  So its grandpa describes a playful big spotted quill  In May with its tutor it sketches a frosty snazzy golden cashew  Till it smiles at a faithful purple tutu
- In June Carol watches a nimble glowing shy striped cassette  And her teammate waits for a tender sleepy white jet  Before bed she visits a toasty golden machine  While she points at a sparkly red bean  At supper she remembers a chirpy purple lilac  But her babysitter hugs a neat quiet bumpy spotted track  On Sunday she counts a careful striped crown  And as her godmother names a mighty red clown

## v1.0.307 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: Palettes stay open to try one after another. Details in esp32/CHANGELOG.md.

## v1.0.306 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: movable marbles, Spin a seed from anywhere and much faster, round buttons everywhere, American spelling. Details in esp32/CHANGELOG.md.

## v1.0.305 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: default palette now the app's nine pairs (Silver, Starlight added). Details in esp32/CHANGELOG.md.

## v1.0.304 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: new words as one scrolling list, seed kept by default with a Forget on restart setting. Details in esp32/CHANGELOG.md.

## v1.0.303 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: buttons bigger and sized by importance (word count 12, then 24). Details in esp32/CHANGELOG.md.

## v1.0.302 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: Settings as marbles in groups, camera-style microphone picker, round single buttons. Details in esp32/CHANGELOG.md.

## v1.0.301 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: Settings > Game, a bowl of marbles to push, throw, add and take away. Details in esp32/CHANGELOG.md.

## v1.0.300 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: the frame-rate count blends in with the app's blues, with no box. Details in esp32/CHANGELOG.md.

## v1.0.299 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: numbers on an odometer-style wheel, round toggles, and marbles that jiggle in place when you go back to a screen. Details in esp32/CHANGELOG.md.

## v1.0.298 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: the rotation screen is just sideways numbers, like the screensaver's seconds. Details in esp32/CHANGELOG.md.

## v1.0.297 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: the marble buttons now fall at real gravity (1 g for the 1.8-inch screen) instead of about a fortieth of it. Details in esp32/CHANGELOG.md.

## v1.0.296 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: the marble buttons are much bigger and fill most of the screen, and the screensaver options lose the Tap to wake line. Details in esp32/CHANGELOG.md.

## v1.0.295 (2026-12-24)
Make a palette: every pair now reads well, and the circles are plain.

- When none of a color set's dark shades reaches 7 to 1 on its light shade (Open Color's red on its pale red was 4.9), the darkest one is taken a little darker, keeping its hue, until it does, so QR codes on those cards scan.
- The circles in Make a palette show "Aa" like the ones in Colors, instead of cut-off names such as "Grap"; the full names stay in the line under them.

Samples, 12 words:
- On Wednesday with its stepfather the rabbit discovers a peppy purple spade  And as it laughs at a curly white blade  In the woods it likes a chatty sleek tall spotted mug  And so its schoolmate thinks of a lively pug
- A rhyme for Paul  And his sparkly red stall  By the lake he describes a dreamy new striped slab  But as he watches a starry crab  At supper he loves an icy squid  So he dreams of a jolly golden lid
- On Friday the ferret picks a brave jolly new striped mitt  And yet it follows a zippy kit  In June it names a chirpy snowy purple quail  As it looks for a rosy white scale
- The pig points at a lovely polished purple veil  While it names a wiggly tidy chirpy spotted trail  On Thursday with its grandma it wishes for a rosy faithful white king  So it sees a striped sling
- The parakeet smiles at a cool purple baboon  And as it looks at a comfy bouncy red balloon  At noon it pictures a chirpy friendly tender golden hedge  And yet it admires a frosty wavy white wedge

Samples, 24 words:
- With her best friend Emily draws a wobbly lovely dainty spotted hub  And so she thinks of a squeaky friendly striped shrub  In July with her tutor she imagines a neat golden baguette  As she admires a fuzzy red pet  At last with her classmate she looks for a chatty icy cheeky purple trail  Till she looks at a starry white snail  At supper she cheers for a nifty striped cyclone  So her teacher meets a mighty quiet purple trombone
- At night with its grandfather the beaver looks for a peppy starry silver cork  And it wishes for a dreamy stork  At last with its godfather it waits for a snug purple indigo  And as it thinks of a misty golden banjo  Last week with its grandma it remembers a bashful tidy toasty white gate  So it sings of a new red crate  By noon it looks at a twinkly tall striped chain  And so its tutor hopes for a chatty lovely spotted plane
- With its stepmother the horse meets a big dashing golden stilt  And next it describes a neat quilt  At supper with its grandfather it looks for a lovely curly wavy striped queen  And as it waves at a squeaky cheeky purple submarine  At last it shows us a twinkly spotted bead  As its classmate follows a red steed  Yesterday it cheers for a sparkly glossy white alarm  Till it greets a snazzy frosty cheerful golden arm
- At lunch with his grandma Martin hears about a nifty chatty striped jack  And as he admires a polished glossy spotted tack  On Tuesday he notices a white pet  But he describes a nimble dashing rosy red jet  On Saturday he points at a twinkly sleek chilly purple hill  But as he hopes for a bumpy sturdy golden grill  At noon he sketches a misty friendly cheeky striped parachute  And so he praises a white fruit
- With her classmate Irene notices a fluffy faithful quiet green pram  But as she talks about a bumpy sturdy fair golden ham  By noon with her playmate she sketches a red mug  Till she paints a snazzy purple bug  In July she describes a curly twine  And yet she searches for a polished cheeky spotted spine  In the evening she dreams of a playful toasty white mandolin  So she imagines a shaggy squeaky nimble striped twin

## v1.0.294 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: the screensaver's balls get sudden kicks and there are three of them, and the puck now reads the short Type live parts the app sends since v1.0.285. Details in esp32/CHANGELOG.md.

## v1.0.293 (2026-12-24)
Colors: you can now change the app's palette, and two of Apple's laptop finishes join the default colors.

- New Colors link at the bottom, after Download for offline use. It shows the palette as circles, each a card color with its writing color. Tap one to change either color; the editor shows a sample card and warns when the contrast is under 7 to 1, which QR codes on the cards need.
- Add a color, Remove this color, and Back to the default colors. Use these colors keeps the palette on this device only (localStorage phraseToSeed.palette, a list of [card, writing] pairs) and reloads the page.
- Make a palette builds seven pairs, each a light and a dark shade of one hue, from Open Color 1.9.1 or the Tailwind CSS 3.4.17 colors. Both files are copied unchanged from their npm releases into external/, with hashes in HASHES.sha256 and sources in SOURCES.md. The Tailwind file is read as text and never run.
- Default palette: Glacier, Burgundy, Deep Blue, Lavender, Sage, Citrus and Indigo, now with Silver (#E3E4E5) written in Space Black (#2E2C2E) and Starlight (#F0E4D3) written in Midnight (#2E3642). Apple publishes no hex values for its finishes; these were read from Apple's own swatches on apple.com/mac/compare. Sky Blue (#C8D8E0) is left out because it is almost the same as Glacier. Space Gray (#7D7E80) is left out because no writing color reaches 7 to 1 on it (black gets 5.2).
- A color of your own close to the page's light blue is shown inverted, like Glacier and Indigo.

Samples, 12 words:
- Gabriel waits for a silly twinkly golden trapeze  And as his grandpa looks at a dainty nimble red breeze  On Saturday with his godmother he points at a shiny striped wok  Till he hugs a jolly spotted block
- By noon Nina looks for a fresh peppy striped mule  And so she spots a chirpy spotted school  In the woods with her godfather she remembers a snowy misty white caravan  So she meets a windy golden pan
- With his big brother Walter imagines a careful painted sleek white bassoon  So he waves at a faithful red baboon  On Thursday with his grandpa he sees a polished striped pew  And he dreams of a starry purple statue
- With his teacher Harry spots a snug purple dam  And as he looks for an orange lamb  At dusk he counts a snowy tender golden mistletoe  As his playmate describes a fluffy shiny red banjo
- In a dream Ava dreams of a peppy purple nest  And so she loves a twinkly fair golden vest  In June with her schoolmate she remembers a sleepy shaggy quiet white drone  And she sings of a striped stone

Samples, 24 words:
- The lamb whispers about a huge striped quake  But its grandma smiles at a starry squeaky frosty spotted cake  At dusk with its grandfather it waves at a fuzzy misty golden thermostat  But as it hugs a comfy bouncy red rat  At supper with its tutor it sees a shiny chilly white boar  And it admires a cheerful painted purple centaur  On Friday it points at a careful chirpy golden tack  Till its stepmother picks a rainy shack
- Dave watches a bouncy silver suit  Just as he wants a spotted boot  Yesterday with his godfather he hugs a nifty red park  And he draws a shiny snowy white bark  In July he points at a mighty sparkly cloudy striped balloon  But as he discovers a windy polished shaggy golden prune  At last he picks a starry lovely cheeky purple ray  Till he admires a bumpy peppy curly spotted cafe
- Meet Jane  With a huge blue plane  At last she sings of a painted sturdy white pan  But as she imagines a fluffy red sedan  By noon she loves a purple banjo  And her babysitter wishes for a mighty tall striped buffalo  At noon she watches a curly golden shack  So she pictures a wavy polished snug spotted snack  On Thursday she paints a jolly glossy spotted lamp  And as she shows us a lovely starry purple camp
- Meet Ted  With a peppy royal green sled  On Monday he looks at a wobbly striped buffalo  As his schoolmate sketches a zippy purple calico  In July with his grandpa he dreams of a sleepy white smock  But as he names a careful spotted sock  On Saturday he wants a groovy red rope  And yet he discovers a shiny tender nimble golden antelope  On the porch he draws a chilly wiggly purple brake  Till his godfather follows an icy red quake
- At the library with its grandma the dolphin draws a jolly stork  And yet it loves a golden cork  At dusk it counts a polished wiggly chirpy striped hound  But as its babysitter sings of a spotted mound  On Sunday it sketches a bashful cheerful white cuckoo  And it finds a squeaky careful wobbly red cashew  At the fair it describes a sturdy toasty peppy purple chain  But its stepmother searches for a dashing new golden crane

## v1.0.292 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck: Settings > Colours lets you pick a palette (the app's pastels by default, Nord, Catppuccin, Solarized, Dracula), make one, or set your own colours. A palette is the same light and dark pairs as PASTELS. Details in esp32/CHANGELOG.md.

## v1.0.291 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- The puck's marble buttons now use the app's own palette (Glacier, Burgundy, Deep Blue, Lavender, Sage, Citrus and Indigo), the same light and dark pairs as the cards. Details in esp32/CHANGELOG.md.

## v1.0.290 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- puck v1.0.290 (release/puck-v1.0.290.bin in esp32/) makes the marble buttons the puck's button style: each screen's choices drop in as round buttons of different sizes and settle at the bottom. With no seed, the puck now starts with Create a wallet or I have a wallet. The details are in esp32/CHANGELOG.md.

## v1.0.289 (2026-12-24)
The old phone's steps say "On the old phone" at the top.

- In Create a wallet and I have a wallet for this phone and an old phone, the label at the top now reads On the old phone, since that is where the first step happens, and the line under it says to start there with this page open.

## v1.0.288 (2026-12-24)
Links inside pop-ups look like links.

- A link inside a pop-up, such as "Phrase or seed? How this app is different", "Leave them out", "Play without a key" and "Show it as a QR code", is now plain underlined text in the pop-up's own color. Before, it picked up the page's colored gradient button style.

## v1.0.287 (2026-12-24)
Phrase or seed? is a card like the sections under it.

- The new Phrase or seed? section now has the same navy card as Why this is the safest wallet and Verify it yourself, first in the row of three.

## v1.0.286 (2026-12-24)
A puck release; the page is unchanged apart from this number.

- The puck's software is now puck v1.0.286 (release/puck-v1.0.286.bin in esp32/), the first under the shared number. It puts the letter ring and the word window on one screen, softens the word list's edges, moves the brightness sun with the bar, lets screens with a code dim after an extra wait, and brings back the iPod interface under Settings. The details are in esp32/CHANGELOG.md, and esp32/docs/SOUND-RESEARCH.md covers how to make the sound faster and more reliable.

## v1.0.285 (2026-12-24)
Notes from the break: a way in for each kind of user, a bigger poem dictionary, and Type live that sends only what's new.

- **One version number for the app and the puck.** From this version on there is one number, PAGE_VERSION. A release that changes the puck names its file release/puck-v1.0.N.bin with the same number.
- **Create a wallet and I have a wallet.** The empty box now offers these two under New phrase, in place of "or a hidden wallet" and "or a puck". Each asks which devices you'll use: this phone only, this phone and a puck, or this phone and an old offline phone. Then it lists the same steps every time for that case, each saying which device it happens on, with the main button for the first step. The hidden wallet is now under Create a wallet.
- **Phrase or seed?** A new section under the cards, also linked from Create a wallet and I have a wallet. It explains that most wallets use BIP39 words from one list of 2,048, while this app takes any phrase you like and turns it into those words. It also says that the phrase makes the seed but never the other way, and why a phrase is better than the seed alone. It asks you to keep both on paper and keep a copy of the page from GitHub. It shows the phrase-to-seed function in three plain steps, and suggests writing a phrase of your own, with the poems only for ideas.
- **Download for offline use.** A new link under the cards, after the Sound test. It opens the steps and a button to download the zip from GitHub: unzip it, check it with sha256sum -c RELEASE.sha256, serve it with python3 -m http.server 8000, and keep it with your paper.
- **Copy buttons** on the Python and command blocks in Verify it yourself.
- **Why this is the safest wallet:** "and its customer list" is gone. It now says you trust the company's software, and trust that it hasn't been updated or modified, with or without your knowledge. A new line says that trust has to cover every future version too, since an update can change what the device does with your keys.
- **Rhymes may be BIP39 words.** Most plain things are BIP39 words (cat, boat, cake), so the rhyme list grew from 313 to 681 things in 196 families. Each was found and checked with WordNet, the CMU Pronouncing Dictionary and word frequencies: true rhymes only, no sound-alikes, no joined words, nothing odd or unpleasant. A BIP39 rhyme doesn't use up the poem's BIP39 limit. New poems allow BIP39 words by default. To leave them out, there is one quiet line in Create a wallet: "New poems may hold BIP39 words. Leave them out". Then a poem rhymes only from the other words. The choice stays on this device.
- **More describing words, verbs and line starts:** describing words 37 to 116, verbs 24 to 50, line starts 42 to 76.
- **Old poems keep their seed.** The seed comes only from the text, through the same steps as before. The word lists only shape the poems the page suggests.
- **Type live sends only the new letters.** Each pause now plays one short part with the new letters, the one byte before them as an overlap, a position, a count and a check: 9 bytes for one letter, or 17 encrypted, instead of 25 or 57 before. The format is 0xC6 (plain) and 0xC7 (encrypted) in js/sound.js. The puck needs the matching update to read it.

Five 12-word samples:

- Here is Ted  And his lazy sparkly spotted sled  At the fair he describes a nifty wiggly white stamp  And as he names a striped lamp  On Thursday he visits a golden hub  Till he greets a shaggy rosy purple sub
- Kate waves at a tender noble purple grill  And her tutor sketches a misty white pill  Yesterday with her stepfather she dreams of a fuzzy snowy striped mandolin  So she praises a lovely spotted chin
- On Wednesday with its tutor the lion names a tidy sleepy spotted shrine  As it wishes for a cloudy curly red valentine  On Saturday it loves a dreamy golden fender  But its grandma smiles at a nifty blender
- Hooray for Jane  With a toasty bright striped lane  On Monday she counts a wobbly white fig  But as her classmate wants a tender wig  In the woods she shows us a faithful red vat  And yet she waits for a spotted flat
- Meet Ted  With a golden bed  On Tuesday he waits for a white pail  When his grandmother follows a quiet red scale  Yesterday he describes a snug purple trombone  And his auntie smiles at a zippy peppy spotted scone

Five 24-word samples:

- At home Ella spots a dreamy sweet sleepy golden mistletoe  Till her grandpa searches for a friendly breezy wiggly purple radio  On Tuesday she meets a tidy coat  And so her auntie sees a misty comfy striped oat  On Wednesday with her stepmother she shows us a peppy spotted citadel  But she laughs at a fluffy motel  On Monday with her playmate she names a cheeky chilly white wheel  But as she notices a shiny red peel
- Hooray for Jane  And her zippy yellow lane  In June she reads about a glowing chilly white bin  And yet she names a fluffy chatty red fin  At noon she points at a sturdy fair striped pine  While she hopes for a sparkly icy bashful spotted shrine  In the evening she looks at a snowy purple cuckoo  So she hugs a starry twinkly golden kangaroo  On the porch with her grandfather she finds a spotted nail  But as she remembers a tidy purple snail
- Meet Jane  With a groovy yellow plane  In October she points at a sleek dreamy spotted cork  And she sees a faithful rainy red fork  On Tuesday with her godfather she wants a jumpy white stamp  As she describes a peppy golden camp  In the woods with her stepfather she draws a painted striped wedge  And as she looks for a sleepy purple ledge  In the evening she searches for a chirpy tender red dome  But as she cheers for a friendly nimble frosty golden velodrome
- At dawn the hamster waves at a comfy squeaky chirpy striped tarp  And it greets a golden harp  In May it watches a neat pew  While its grandpa discovers a spotted cashew  On Wednesday it praises a wiggly white pen  And yet it wants a new red hen  At the fair it shows us a purple rice  Till it pictures a frosty slice  In June it hugs a golden drone  And so its grandmother finds a dreamy red cone
- By the window the tiger describes a jumpy shiny red canary  While it paints a wobbly cherry  On Thursday it waves at a shaggy twinkly chirpy striped spout  And so its tutor cheers for a dainty white snout  On Sunday it draws a chilly windy golden throat  And its stepfather likes a careful snug spotted coat  At dusk it looks for an icy purple telescope  As its playmate notices a cheeky comfy misty spotted rope

## v1.0.284 (2026-12-24)
The puck guide now says Keep on the puck, as puck v0.0.18 and later do.

- "Keep on the card" is now "Keep on the puck" everywhere in the guide and on the Sent screen. The seed stays in the puck's own memory, with no SD card needed, the same as on the puck.

## v1.0.283 (2026-12-24)
The puck's button names in the guide now match the puck.

- The steps now say to tap Listen on the puck's Ready to sign screen, which is the puck's own button name. The guide also names "The phone has it", the puck's button for skipping the watch key once the phone keeps it.

## v1.0.282 (2026-12-24)
The app now guides you through paying with the puck, step by step.

- Each step of a puck payment opens with where the next thing happens, On the puck or On the phone, and one line on what to do there. The words match the puck's own screens.
- In the empty phrase box, under "or a hidden wallet", there is a new link, "or a puck". It lists the whole routine and where each step happens: bring your seed on the puck, scan its watch key, make the payment, play it to the puck, hold to sign on the puck, scan the signed payment, send, then wipe the puck if you picked Use once.
- The payment screen is now "Play the payment to the puck", with Play to the puck as its main button. When the 5 plays finish, it says to check the payment on the puck and hold to sign, and Scan the signed payment becomes the main button.
- The payment's QR code is now behind a link, "Signing on an offline phone? Show it as a QR code", because the puck has no camera.
- After sending, the Sent screen says to wipe the puck if you picked Use once.
- The watch key note now ends with "To pay, tap Send on a card."

## v1.0.281 (2026-12-24)
The check on every part is on again, for puck v0.0.16 and later.

- Each part of a sound message carries its own 2-byte check again, as in v1.0.279. From now on the app always uses the newest puck format and doesn't fall back to older ones; the puck is updated to match. This needs puck v0.0.16 or later.

## v1.0.280 (2026-12-24)
Back to the parts your puck reads now.

- v1.0.279 sent the new parts with their own check, but puck v0.0.16, the first that reads them, isn't out yet, so payments would not have reached the puck you have. The app sends the old parts again (each message still ends with its 4-byte check). The new parts are ready in the code and switch on once puck v0.0.16 is out.

## v1.0.279 (2026-12-24)
A check on every part of the sound, so the puck keeps each good part.

- Each part of a sound message now carries its own 2-byte check (the first 2 bytes of SHA-256 of the part). The puck drops a part whose check fails and keeps every good one across the 5 plays, so a later play only has to fill in the parts it missed. The check on the whole message, at its end, stays as it was, and the puck still stops listening once that one matches.
- This needs puck v0.0.16 or later, which reads the new parts (kind 0xC5: 0xC5, message id, part number, part count, up to 122 bytes, 2-byte check). Older pucks don't read them, so update the puck first.
- Locked sound (with the puck's key) is split the same way, after it is locked.

## v1.0.278 (2026-12-24)
Play to the puck plays 5 times and stops by itself.

- A payment played to the puck (and the Sound test) now plays 5 times and then stops, instead of looping until you stop it. The line under the button says which time is playing, for example "Playing 2 of 5 times, part 1 of 3", and when it has finished, the button reads Play again.
- Each time plays every part of the payment, so a part the puck missed once is caught on a later time.
- No change to what is sent: every message already ends with a 4-byte check from SHA-256 of the whole message. The puck puts the parts together, checks it, and stops listening as soon as the check matches, even if the phone is still playing. A payment whose check doesn't match is never shown.

## v1.0.277 (2026-12-24)
Type live in the Sound test.

- A new Type live switch under Play to the puck. With it on, what you type goes to the puck as you type: after a short pause (0.3 seconds) the new letters play once as a short chirp, as a CARDS:TYPE1 message, and the puck adds them to the text on its screen. This needs puck v0.0.11 or later, in its Sound test.
- It uses the puck's key if you scanned one with Play to the puck in the same sheet, otherwise it plays plain. The line under the switch says what was sent and whether it was encrypted.
- Deleting letters sends nothing for now; the next letters you type are sent from where the text is then.
- Each piece goes as one part, so it has one start tone. A few letters plain take about 2 seconds to play; with the key about 4, since the key's lock adds 33 bytes.

## v1.0.276 (2026-12-24)
The first card's balance shows too.

- The first address card checked its balance before the page had put the card on screen, so the check was skipped. The first check now waits a moment, so every card shows its balance.

## v1.0.275 (2026-12-24)
The balance shows on every card, under the address.

- The first cards could show no balance, because they were made before the wallet code had loaded; they now wait for it. The balance line also went above the card's buttons on some cards; it now always sits under the address.

## v1.0.274 (2026-12-24)
Words on the card buttons, the balance on the card, and the address number by the coin logo.

- The buttons on each address card are short words instead of icons: Key and Send on the left, Copy and Share on the right. Key turns the card over to its private key, and reads Hide while the back shows.
- Receive is gone. Its QR code was already on the card, and the balance it used to check now shows on the card itself.
- The balance: nothing shows until the balance has been seen once. While the device is online, each card checks its address when it appears and every five minutes, and shows the balance with a filled dot. When the device is offline, or a check fails, the card keeps the last balance seen, with a hollow dot and the time it was seen. For a watch key the balances are kept on this device along with the watch key. For a phrase they are kept only while the page is open, so an offline device keeps no record of its addresses. Checking a balance asks a public block explorer about that one address, as the old Check balance button did.
- The address number (#1, #2 and so on) sits next to the coin logo in the middle of the card, and stays there when the card turns over. The back still shows the derivation path, the private key and its QR code, without the address number repeated.

## v1.0.273 (2026-12-24)
Forget this watch key, inside the watch key's own text.

- The text under a watch key on the first card is a little shorter: "This is a watch key. This device sees your addresses and balances and makes payments for your offline device to sign, but it can never spend. It stays on this device until you clear the box or forget this watch key. A private window forgets it when it closes."
- "forget this watch key" in that text is an underlined link that opens the same Forget question as before. The separate link under the cards is gone.

## v1.0.272 (2026-12-24)
Camera controls like the iPhone Camera app, a front camera, and a square you can see.

- The lens buttons now look like the iPhone Camera app's: small grey round buttons at the bottom of the picture, 0.5 for the ultra-wide and 1 for the main camera (and 2 for a telephoto where there is one). The one in use is larger and reads 1× or 0.5×.
- A switch button at the bottom right, a camera with two turning arrows like the Camera app's, turns to the front camera and back. The front camera picture is shown mirrored, as in the Camera app, and the lens buttons hide while it's on.
- The square on a found code was drawn, but the scanner closed straight after the read, so it never showed. Now the square stays on the code for a moment before the scanner moves on.

## v1.0.271 (2026-12-24)
A stronger, faster QR reader, and the puck key camera starts on the ultra-wide.

- New QR reader: zxing-cpp, the C++ version of the widely used ZXing reader, built to WebAssembly (zxing-wasm 3.1.9). It's pinned like the other libraries: copied unchanged into external/zxing-wasm-3.1.9, hashes in external/HASHES.sha256, and where it comes from in external/SOURCES.md. npm's provenance record says GitHub Actions built it from Sec-ant/zxing-wasm commit 2c00298. It loads from this folder when a scanner opens, and nothing is fetched from anywhere else.
- In a test on pictures the size of a phone's camera picture, it read the puck's key code four to five times faster than the old reader, so the scanner can look at more of the picture in full detail, more often. The old reader stays as a backup if the new one can't load.
- The puck key camera starts on the ultra-wide camera where the phone has one, since that's the one that read the puck's code on your iPhone. If no code is read in 3 seconds, it switches to the next camera by itself, and keeps going until a code is read or you press a camera button.
- The line under the camera says which reader is working (zxing or qr).
- The camera buttons sit together on a dark blue strip. The camera in use is solid light blue with bold dark blue text and a check mark; the others have no fill and are dimmed. The line under the camera also starts with which camera is in use, for example "Using the Ultra wide camera".

## v1.0.270 (2026-12-24)
Exposure that follows the light on the code.

- Twice a second the scanner looks at the middle of the picture and counts how much of it is burnt out to white. If more than about 8% is, it turns the camera's exposure down one step, and keeps going until the dots show. When the middle gets dark again, it turns the exposure back up.
- This only works where the browser lets a web page set the camera's exposure. Where it doesn't, the reader darkens and stretches every picture in software whenever the middle is burnt out.
- The line under the camera now says which of the two is happening, the exposure step, and how much of the middle is burnt out.
- The fixed two steps darker from v1.0.268 is gone, since the exposure now follows the light.

## v1.0.269 (2026-12-24)
Fixes the app turning down the puck's key.

- The puck writes its key in base32 with = padding at the end (CARDS:KEY1:...JQ====). The app only took the key without the padding, so even when the scanner read the puck's code, it treated it as "not a puck key". It now takes the key with or without the padding. Checked on the puck's exact screen picture of its key code: our reader reads it, and the app now takes the key.
- Tested further: on copies of that picture made blurry or small, the app's QR reader does worse than a phone's own camera. A stronger open-source reader may come next.

## v1.0.268 (2026-12-24)
Reading a QR on a bright screen that burns out the picture.

- Exposure: where the browser lets a web page set it, the scanner turns the exposure down (up to two steps darker) and measures the light in the middle of the picture, so a bright screen doesn't burn out the dots. Not every browser allows this; the small line under the camera now lists what this browser lets the page set, and which of them the scanner set.
- Glare pass: every few frames the reader also tries a darkened copy of the picture. It measures the code's own grey levels in the middle third, spreads them over the full range and darkens the light greys most. In a test, a code with dots only slightly darker than the white (238 against 250) went from not read to read.

## v1.0.267 (2026-12-24)
Easy to see which camera is in use.

- The camera in use is now solid light blue with dark blue bold text and a check mark. The others are see-through outlines with plain text, so the difference shows at a glance.

## v1.0.266 (2026-12-24)
The Sound test text shows up on the puck as it comes in.

- The puck shows the parts of a message it has so far, but a short test text went as one big part, so it only appeared at the end. The Sound test now sends its text in small parts of 24 bytes, so the puck shows it a few words at a time. This works the same with the puck's key. "Hello puck" is now 2 parts, or 3 with the key.
- A longer test text takes a bit longer in all, because each part has its own start tone. The line in the Sound test shows the parts and the time for one round.
- Payments still go in big parts, which take less time in all.
- No puck update needed: the puck already takes any part size up to 124 bytes, up to 64 parts.

## v1.0.265 (2026-12-24)
Scanning a small code from further back, and the square only on a real code.

- The camera picture on the screen now shows the middle of what the camera sees, twice as big, with no button. You can hold the phone back where it focuses, and the puck's small code still looks big. The reader uses the camera's full detail, not the screen's.
- The square was sometimes far from the code. The reader's guesses at a code's three corner squares are often stray spots, and the square was drawn on those. Now it only goes up when the three spots form a square with a right angle, seen twice in a row, or when the code is read.
- A small line under the camera says the camera's picture size and name, the part of the picture being read, and whether a code was read, seen but not read yet, or not seen. It's there to read out when a code doesn't scan.

## v1.0.264 (2026-12-24)
Fixes no sound after scanning the puck's key on iPhone.

- The cause: an iPhone only lets a web page start sound inside a tap. After the key scan, the sound started from the scan rather than from a tap, so the phone held it back and the button stayed on Starting.
- Now the sound output is opened during the tap on Play to the puck, before the camera opens, and the camera is turned off before the sound starts. The page also asks the iPhone for plain playback rather than recording, where Safari supports that.
- If the phone still holds the sound back, the line under the button says so, and one more tap on Play to the puck plays it with the key it already has. "Play without a key" also opens the sound in its own tap.

Reading the puck's small, bright key QR as it is now (puck v0.0.7):
- The camera asks for a sharper picture, up to 3840 by 2160, so the code has more dots to read even when the phone is held back far enough to focus.
- The scanner now tries a new frame about every 30 ms instead of 80, and takes turns between a small middle square at full detail, the same square with its contrast stretched (a bright screen washes out the dark dots), a bigger middle square, and the whole screen. In a test, a washed-out code that the reader missed was read once its contrast was stretched.

## v1.0.263 (2026-12-24)
A button for each camera in every scanner, and better focus where the browser allows it.

- Under the camera picture there is one button for each back camera the phone has: Main and Ultra wide on a phone with two, plus Telephoto on a phone with three. On phones that don't name their cameras, they show as Camera 1, Camera 2 and so on. The one in use is filled in.
- The scanner starts on the main camera. Safari on iPhone often starts on a "dual" camera that switches lenses by itself, which can make the picture jump and lose focus up close.
- Focus: the scanner asks for focus that keeps adjusting, and on browsers that allow it (Chrome on Android) a tap on the picture focuses there. Safari on iPhone doesn't let a web page control focus at all, so the phone focuses by itself. Like every phone camera, it can't focus closer than about 10 cm, so holding the phone about 20 cm from the puck works best.

## v1.0.262 (2026-12-24)
The scanners read at normal zoom, with no Zoom button.

- The Zoom button is gone, and the puck key camera no longer starts zoomed in. The camera reads the code as it is.
- To read a small code at normal zoom, the scanner now looks at the middle of the picture at full detail every other frame, and at the whole part on the screen in between. Phones with a built-in QR reader in the browser already read the full picture.
- If the phone starts on its ultra-wide back camera, which can't focus close, the scanner switches to the main back camera.
- Still the same: a sharper picture (up to 1920 by 1080), focus that keeps adjusting, and the light blue square on the code as soon as the camera sees it.

## v1.0.261 (2026-12-24)
Scanning the puck's key, and a square on every QR code the camera sees.

- Why the puck's key didn't scan: the puck draws its key QR quite small (about 15 mm across), so the phone had to be very close, closer than most phone cameras can focus. The app also asked the camera for its default picture, which on many phones is small (640 by 480), so the code's dots were too fine to read from further away.
- Every scanner now asks for a sharper picture (up to 1920 by 1080) and for focus that keeps adjusting, and reads the code from the part of the picture on the screen.
- A Zoom button (1×, 2×, 3×) sits in the corner of the camera. It uses the phone's own zoom where the browser allows it, and otherwise looks closer at the middle of the picture. The puck key camera starts at 2×, so you can hold the phone further back, where it focuses.
- As soon as the camera sees a QR code, a light blue square is drawn on it, following the code as you move, like the scanner for adding a device to a home. When the code is read, the square fills in for a moment before the sheet moves on.
- On the puck side, a bigger key QR will help too. That change goes to the puck.

## v1.0.260 (2026-12-24)
Encrypted sound to the puck, for puck v0.0.6 (v0.0.5 and older play without a key).

- Play to the puck (on a payment) and the Sound test now open a small camera first. Point it at the secret key the puck shows as a QR, and the sound goes encrypted with that key, so someone listening nearby hears only noise.
- The encryption is AES-256-GCM, built into the browser (Web Crypto), so there is no new library. The puck's QR is CARDS:KEY1:<base32 of 32 random bytes>. The sound carries 0xE1, the key's id (first 4 bytes of its SHA-256), a random 12-byte nonce and the encrypted message with its 16-byte check. That adds 33 bytes, so "Hello puck" is 59 bytes and still one part. js/sound.js has the full layout, and the same test vector went to the puck side.
- "Play without a key" stays under the camera for a puck that shows no key (v0.0.5 and older). The line under the button says whether the sound is encrypted.
- The app keeps the key only while that sheet is open, and forgets it when you close it.
- v1.0.259 (fresh code for each version) hasn't been pushed yet either, so both go in the next push.

## v1.0.259 (2026-12-24)
Fixes "Sound test for the puck" going missing under Verify it yourself.

- The likely cause: the browser kept older copies of the page's own files (GitHub Pages lets them be kept for a few minutes), so a new index.html could run with an older js/wallet-ui.js that has no sound test. The page's own files now load with the version on their address (for example js/wallet-ui.js?v=1.0.259), worked out from PAGE_VERSION, so every version gets its own files and PAGE_VERSION stays the only place the version is written. The outside libraries keep their fixed addresses, since their versions never change.
- Belt and braces: the sections under the cards (Why this is the safest wallet, Verify it yourself, Sound test for the puck and Forget this watch key) are checked every half second and put back in their order if anything has taken one away.

## v1.0.258 (2026-12-24)
The page updates itself, the same way as hiu.sh. While it is open and in front, it checks every 5 seconds, and whenever you come back to it, whether the live page has a newer version (read from the live index.html, so PAGE_VERSION stays the only place the version is written), and reloads.

- It never reloads in the middle of something: it waits while a pop-up is open (a payment, a scan, signing and playing sound all happen in one), while a card is turned over, or while the coin list is open.
- While the phrase box holds a phrase, mnemonic or key, it doesn't reload by itself, because a reload would clear the box and the page never stores those. A small navy bar at the bottom says the new version is ready and updates when you tap it. A watch key doesn't count: the page puts it back after the reload.
- After an update the address bar is tidied back to the plain address.
- New file js/update.js.

## v1.0.257 (2026-12-24)
Sound to the puck.

- "Play to the puck" on the online phone's "Payment to sign" sheet, under the QR code. It plays the payment as sound for the puck's microphone, over and over until you tap "Stop the sound", and shows "Part n of m" (and the round) as each part plays, so a part the puck missed comes round again. The QR code stays, for a phone used as the offline device. Closing the sheet stops the sound.
- "Sound test for the puck", under Verify it yourself, opens a screen where you type anything and play it to the puck the same way a payment goes. It shows the bytes of text, the bytes in sound with the label and check, how many parts, and how long one round plays. The puck's own sound test (puck v0.0.2, Home, Sound test) shows what it heard.
- The sound is ggwave 0.4.2, protocol Audible Fast, the same library and tag the puck listens with, with the same frames: 0xC4, message id, part, count and up to 124 bytes each, and a 4-byte SHA-256 check over the whole message. A test message is CARDS:TEST1 followed by the typed text.
- New outside file: external/ggwave-0.4.2/ggwave.js (its WebAssembly is inside it) and its licence, taken unchanged from github.com/ggerganov/ggwave at tag ggwave-v0.4.2, commit 268003b4, with their SHA-256 in external/HASHES.sha256 and external/SOURCES.md. It loads only when sound is first played.
- New file js/sound.js holds the framing and the player.

## v1.0.256 (2026-12-22)
A hidden wallet can now have 12, 15, 18, 21 or 24 words, not only 24.

- The hidden wallet pop-up has a row of lengths at the top, starting on the length picked on the mnemonic card. The order field, "Another random order" and the order card all follow the length: the order uses the numbers 1 to 12 for 12 words, and so on.
- Under the lengths, one line says how hard the actual wallet is for someone who has the poem and suspects a hidden wallet, worked out as every order of the words less the ones the checksum rules out, at about a million wallets a second: 12 words about 25 bits (weak, under a minute), 15 about 35 bits (weak, under a day), 18 about 46 bits (fair, years for one computer), 21 about 58 bits (strong, thousands of years), 24 about 71 bits (very strong). The two weak lengths show in red.
- Shorter poems fit sooner: about one in 16 at 12 words, up to one in 256 at 24, and the Generate button says how many tries to expect.
- Picking another length on the mnemonic card while a hidden wallet shows no longer just removes the apparent and actual switch: the pop-up opens at the new length, with a new random order, ready to make a hidden wallet of that many words.

## v1.0.255 (2026-12-22)
The hidden wallet pop-up now starts with a random word order, made from the browser's secure random source with no bias, in place of the 1 2 3 4 24 23 22 21 pattern, because a pattern is the first thing someone would try. "Another random order" makes a new one, and you can still type your own. An order you already set stays as it is when you open the pop-up again.

## v1.0.254 (2026-12-22)
- The two wallets of a hidden wallet poem are now called the apparent wallet (the 24 words as written) and the actual wallet (the same words in your order), on the switch, in the pop-up and in Verify it yourself.
- New "Word order" card under the mnemonic card, in Sage, while a poem fits an order. It shows the 24 numbers in rows of six, each with its place, and a line saying to keep it on its own paper, apart from the poem. Its X takes the order away (back to the apparent wallet), the pencil opens the hidden wallet pop-up to change it, and copy copies the numbers.
- The hidden wallet pop-up now says that a random order is much harder to guess than a pattern.
- Optional passphrase, sometimes called the 25th word: "Passphrase…" at the bottom of the mnemonic card's word-count list. It is the standard BIP39 passphrase, so it works with any number of words and with the actual wallet too, and every passphrase opens a different wallet. Once added, a "Passphrase" card in Lavender shows it under the mnemonic card, with X to remove it, the pencil to change it and copy. The address cards, Receive, Send, the private key backs and the watch key all follow the wallet the passphrase opens. The pop-up says to write it on paper exactly as typed.
- The page never stores the order or the passphrase. Clearing the phrase box takes both away.

## v1.0.253 (2026-12-22)
Hidden wallet: one poem, two wallets. Its 24 words as written open a decoy wallet; the same 24 words in an order you choose open a hidden wallet. Both are valid BIP39 mnemonics, each with its own checksum word.

- To start: "or a hidden wallet" under New phrase in the empty phrase box, or "Hidden wallet…" at the bottom of the mnemonic card's word-count list.
- The pop-up asks for your order: which word comes first, second and so on, as the numbers 1 to 24. It starts with 1 2 3 4 24 23 22 21 5 6 7 8 20 19 18 17 9 10 11 12 16 15 14 13, and "Random order" makes a new one from the browser's secure random source. A red note says to write the order on its own paper, kept apart from the poem, because the page doesn't keep it.
- "Generate a hidden wallet" tries poems until one's 24 words are also valid in your order. About one in 256 fits, so it usually takes a minute or two; a bar and a count show progress, and Stop ends it. Each try goes through the same slow phrase-to-seed step as always, so the poem alone, with the order, recreates both wallets.
- With a phrase already in the box, "Check the phrase in the box" tests it against your order, and says plainly if it doesn't fit.
- Once a poem fits, a "Decoy wallet | Hidden wallet" switch sits under the mnemonic card. It shows the hidden wallet first. The mnemonic card, the address cards, Receive, Send, the private key backs and the watch key all follow the wallet the switch shows. Any other new phrase starts on the decoy, and the switch goes away when the words no longer fit.
- Verify it yourself has a third test vector: the phrase "Hidden wallet test 5", its decoy and hidden 24 words in the order above, and the first Bitcoin address of each, checked live by the page.
- js/page.js now shares its poem maker and its phrase-to-words step with the rest of the page (Generate uses the same two functions, so nothing about Generate changed).

## v1.0.252 (2026-12-22)
The watch key moved onto the 12-word mnemonic card. It is now a plain line icon (a small QR code) at the card's top left, right next to the X, in the card's own text color like its other icons, so the label stays centered and the copy and share icons stay on the right. Tapping it opens the watch key as before: a QR code with a copy icon, in the card's colors turned around. The "Watch key" link under the address cards is gone. "Forget this watch key" stays under the cards on the online device.

## v1.0.251 (2026-12-22)
Nothing in the app is meant to be memorised or kept in your head, not even the phrase: it is always written down on paper, by hand or printed. The wording now says so everywhere.

- "Why this is the safest wallet": the last point now says that your phrase, written by hand or printed on paper, is the backup (it said "the phrase in your head").
- The hidden generator's hints and the wallet sheet notes no longer ask you to remember or memorise anything: the phrase is typed exactly as written down, and the split-sheet key is written on its own paper, kept apart from the sheets.
- The page description and the README say the same.

## v1.0.250 (2026-12-22)
One page, one version, one change log. The wallet is now part of the app itself.

- index.html is now the app with the wallet in it (what was wallet.html, w0.1.1): Receive and Send on every coin card, the watch key, and "Why this is the safest wallet". wallet.html, cards.html (the older two-device wallet, whose code the app reuses) and generator.html (the old phrase generator) are gone, along with js/cards.js and css/cards.css; all of them stay in the git history. The three change logs are merged into this one, and versions carry on from v1.0.249.
- The online device now remembers a watch key: once one is in the phrase box, it comes back the next time the page opens. It is kept in the browser's local storage, which every browser deletes when a private window closes. "Forget this watch key", under the address cards, removes it after a short confirmation, and so does clearing the box. Only a watch key is ever stored; a phrase, mnemonic or private key never is.
- New "Verify it yourself" section under the cards, beside "Why this is the safest wallet". It gives two test vectors anyone can check in other tools (a phrase with its 12 words and first Bitcoin and Ethereum addresses, and the standard BIP39 test mnemonic with its addresses), and the page checks itself against them when the section opens. It also gives a few lines of Python that turn the phrase into the same 12 words without this page, the exact random source and code that makes new phrases, the only block explorers the page ever talks to and when, and how to check every file against RELEASE.sha256 and run the page offline.
- RELEASE.sha256 is new: the SHA-256 of every file in the release.

## v1.0.249
The back of an address card now has a QR code of the private key, laid out like the front: the QR on the left in the same place and size as the address QR, and the derivation path and the private key in lines beside it, with the copy icon still next to the key. The QR takes the back's colors. As before, the key is worked out only while the back shows, and the card turns back over by itself after 5 seconds.

## v1.0.248
The page background now has the same soft sheen as the light cards: a little lighter at the top left and a touch darker at the bottom right, over the same light blue #C8D3EA. The sheen stays still while the cards scroll over it. The link preview picture matches: its page has the same sheen, and every card in it has the app's own sheen and soft shadow, the stronger sheen on the light Bitcoin and Ethereum cards and the fainter one on the dark phrase and 12-word cards. The picture's address now ends in ?v=23.

## v1.0.247
When you flip an address card with the eye, the back now shows in the card's colors inverted: a light card turns dark on its back and a dark card turns light, with its writing and icons swapped to match. Turning the card over again brings back its own colors.

## v1.0.246
In the link preview picture, the Bitcoin and Ethereum cards now use the app's light palette colors, not their inverted dark versions: Bitcoin is Citrus, pale yellow #F0EDC2 with dark yellow writing #494612, and Ethereum is Burgundy, pink #EAC8CF with dark burgundy writing #411A23. The page, the navy phrase card and the dark purple 12-word card stay as in v1.0.245. The picture's address now ends in ?v=22.

## v1.0.245
The link preview picture's cards are recolored with the app's own palette, picked. The page stays the app's light blue (#C8D3EA) and the phrase card stays navy (#1C2840) with light blue writing. The 12-word card is the app's Lavender, inverted: dark purple #2C1C40 with light lavender writing #D7C8EA. The Bitcoin card is Citrus, inverted: dark yellow #494612 with pale yellow writing #F0EDC2. The Ethereum card is Glacier, inverted: dark slate gray #1C3340 with pale blue writing #C8DDEA. The picture's address now ends in ?v=21.

## v1.0.244
The link preview picture now uses only the app's two base colors: the navy blue #1C2840 and the light blue #C8D3EA, which is also the app's page color. The phrase card and the Bitcoin card are navy with light blue writing, like the phrase card when the app first opens. The mnemonic card and the Ethereum card are the page's light blue with navy writing, set off from the page by a soft shadow. There are no near-miss shades any more, so the mnemonic card is exactly the page's light blue instead of a slightly different one. The picture's address now ends in ?v=20, so apps fetch the new picture.

## v1.0.243
The copy-key warning now looks dangerous on purpose. It has a red warning sign next to the question "Are you sure you want to copy the private key?", a red line under it, "Anyone who gets this key can take the funds.", a thin red edge around the pop-up, a red Copy key button and a plain Cancel button. Cancel is the one that's ready to press, and tapping anywhere else still cancels. Red is used only for this warning; everything else keeps the app's base colors.

## v1.0.242
The warning before copying a private key is shorter and easier to read. It now just asks "Are you sure you want to copy the private key?", in the same size and weight as the other small pop-ups, with its Copy key button. Tapping anywhere else still cancels.

## v1.0.241
The phrase card's label no longer runs over the icons when you paste a key or a mnemonic. The labels are shorter, in the same capitals as PHRASE: a pasted Bitcoin, Litecoin, Dogecoin or Dash key shows as BITCOIN KEY (LITECOIN KEY and so on), a pasted hex key as PRIVATE KEY, and a pasted mnemonic as BIP39 MNEMONIC (they were "Your pasted Bitcoin private key" and "Your pasted BIP39 mnemonic"). The label also keeps clear of the X, the refresh arrow and the icons on the right, and would end in "..." rather than run under them if it were ever too long.

## v1.0.240
The link preview picture (the image that shows when the link is shared, for example in WhatsApp) is redrawn to match the app as it is now. It keeps the same layout and words, "Phrase to BIP39 mnemonic", "Turn any text into a crypto seed phrase." and "Open source. Works offline.", now in dark blue on the app's plain light blue page. On the right, the phrase card is in its starting dark blue with the PHRASE label and its refresh arrow, and the mnemonic card reads 12-WORD over MNEMONIC with its arrow. At the bottom, a Bitcoin and an Ethereum card peek in, drawn like the app's wide address cards, with the eye, the coin logo, the QR code and the address in three lines. All cards are solid colors with plain line icons and soft shadows. The words and addresses come from a throwaway wallet made only for the picture. The picture's address now ends in ?v=19, so WhatsApp and other apps fetch the new picture instead of the old one.

## v1.0.239
The back of an address card is easier to read and the copy warning matches the other pop-ups. The text on the back is bigger, and the address number now comes after the derivation path: DERIVATION PATH on one line, then the path followed by which address it is, for example "m/84'/0'/0'/0/0 (1st address)". The line "Anyone with this key can spend from this address." is gone from the back. The warning before copying the private key is now the same small pop-up as Remove and Replace, beside the copy icon in the card's colors inverted, with one Copy key button; tapping anywhere else cancels. The warning itself says that other apps can read the clipboard and that anyone with the key can spend from the address. The copy icon is a little bigger.

## v1.0.238
On the back of an address card, the copy icon beside the private key first shows a warning: only copy the key to your clipboard if you know what you're doing. "Copy key" copies it; "Cancel" (or tapping outside, or Escape) closes without copying. The card doesn't turn back over while the warning is open.

## v1.0.237
Two more changes made to the preview during the call. The hint in the empty box now reads "Type or paste any phrase, BIP39 mnemonic or private key, or tap below to generate a new phrase." On the back of a flipped address card, the coin's dropdown arrow is hidden and the coin list can't be opened, while the coin logo stays in place.

## v1.0.236
Clearing the phrase with the X and Remove now also puts the phrase card back to its starting colors: the same dark Deep Blue a fresh page load gives, so clearing looks exactly like starting over.

## v1.0.235
Changes made to the preview during tonight's call, logged here together. The eye icon on the address cards moved to the top left, where the X sits on the phrase and mnemonic cards, and its lines are a touch bolder. The flip is now a flat squeeze about the card's middle that doesn't move the card next to it: the row's snapping pauses and its scroll position is held while a card turns. The back shows which address it is next to the derivation path (for example "1st address") and has a small copy icon beside the private key. The back now turns itself over again after 5 seconds instead of 10.

## v1.0.234
The eye's card flip looks like turning a card held by the middle of its top and bottom edges. The card now turns about its own vertical center line and stays in place, with a far, gentle viewpoint so the near edge no longer swings out toward you. The turn is one smooth motion of about half a second, and the face changes when the card is edge-on. The automatic flip back after 10 seconds turns the same way.

## v1.0.233
Each address card has an eye icon, a plain line icon in the card's text color, in the card's top-right corner, across from the coin logo. Tapping it flips the card over, turning it sideways like a playing card, to show the back: the derivation path for that address and its private key, in the coin's usual format (WIF for Bitcoin, Litecoin, Dogecoin, Dash and Zcash, the 64-character secret for Solana, and hex for the others), with a line reminding you that anyone with the key can spend from that address. On a card made from a pasted private key, the back shows the key and says there is no derivation path. The eye then shows crossed out; tapping it again flips the card back, and the card flips back by itself after 10 seconds so the key never sits open on screen. The back keeps the card's colors and size. The key is worked out on the page only when the card is flipped and removed when it flips back; it is never stored or sent anywhere. While the back is showing, the Copy and Share icons are hidden and holding the card doesn't make a picture, so the key isn't copied or shared by accident.

## v1.0.232
The mnemonic card's label, 12-WORD over MNEMONIC together with its dropdown arrow, moves 10 pixels to the left as one group, so it looks centered on the card.

## v1.0.231
The refresh arrow beside PHRASE is lined up better: it sits 3 pixels higher, so it is centered on the middle of the capital letters, and 6 pixels further left, with about 13 pixels of space between the arrow and the word.

## v1.0.230
The circular refresh arrow, which makes a new phrase, has moved from the icons on the right of the phrase card to the top of the card, just left of the PHRASE label. It is the same plain line icon in the card's text color, shows only when there is a phrase, and works as before: if you typed, pasted or changed the text, it first asks with the small Replace button. The NEW PHRASE link in the empty box is unchanged.

## v1.0.229
The address cards have more room around the QR code and the address: the space between the card's edges and its contents is doubled on all four sides, still equal on the left and right. The QR stays the same height as the 3 lines of address text, and the gap between the QR and the text is unchanged. With the extra room the QR shows a little smaller, about 80 points tall for a usual address on a phone, which still scans.

## v1.0.228
The coin groups sit closer together: the gap between one coin's cards and the next coin's cards is about half what it was in v1.0.226. The dots under each coin's cards are moved up a little closer to those cards, and there is still more space below the dots than above them, so they clearly belong to the cards above.

## v1.0.227
Changing the number of words now checks the phrase's strength right away, with no typing needed. If the phrase is the one NEW PHRASE made and you haven't changed it, a new, longer phrase is made to match the new number of words, so it is always strong enough (for example, going from 12 to 24 words gives a phrase sized for 24 words). If you typed, pasted or edited the phrase, it stays exactly as it is, and if it is now too weak for the new number of words, the strength bar shows at once so you know to add more.

## v1.0.226
The "Coins to show" list now looks like the small Remove and Replace pop-ups. It takes the tapped card's colors, inverted, has the same small rounded corners and drop shadow, and opens diagonally below the coin you tapped, moving left or up if it would run off the screen. The page behind it is no longer dimmed. The coins are listed in smaller text with smaller logos, and a coin that shows gets a plain line tick instead of a filled circle. Tap anywhere outside the list to close it.

## v1.0.225
The coin logo on the address cards is a little smaller: 30 points instead of 36.

## v1.0.224
The grey haze behind the cards is gone. It came from the deep shadows made for the old dark background, which on the light blue page looked like a second, darker background behind the cards, more so with more cards. The cards now have soft shadows tinted with the page's dark blue. The dots under each coin's cards now sit right under those cards, with a clearly bigger gap before the next coin's cards, so it's clear which cards they belong to.

## v1.0.223
The page has one plain light blue background from top to bottom, behind the cards and behind the name and version line alike. Leftover layers from the old dark background (a gradient and a fixed background layer) are switched off, every page-level container is see-through, and the phone browser's own top and bottom bars are told to use the same light blue, so no band or edge should show between the card area and the bottom line.

## v1.0.222
The address cards are back to 3 lines of address text instead of 4, and the QR code is the same height as those 3 lines, so it shows smaller than before. The QR and the text stay centered on the card with equal space on the left and right, and the QR keeps its full quiet zone. For a usual 42-character Bitcoin or Ethereum address on a phone, the QR comes out at about 85 to 95 points tall, which phones still scan easily.

## v1.0.221
The two lines of the mnemonic card's label, 12-WORD and MNEMONIC, are centered on each other instead of lined up on the left, so they sit symmetrically. The arrow stays beside both lines, centered on them.

## v1.0.220
The link in the empty box now says NEW PHRASE instead of GENERATE, still in capitals like the other labels. The hint above it still ends "or tap below to generate a new one."

## v1.0.219
The hint in the empty box now reads "Type or paste a phrase, a BIP39 mnemonic or a private key, or tap below to generate a new one.", with generate in normal lowercase letters. The GENERATE link under it stays in capitals.

## v1.0.218
The mnemonic card's label now reads as one name, "12-WORD MNEMONIC": 12-WORD on the top line and MNEMONIC under it, with the arrow still beside both lines. The word-count choices read 12-WORD, 15-WORD, 18-WORD, 21-WORD and 24-WORD (they were 12 WORDS and so on).

## v1.0.217
The refresh arrow now checks before it replaces your own text. If the box still holds the last phrase the app made, refresh makes a new one at once, as before. If you typed, pasted or changed anything, including a pasted mnemonic or private key, tapping refresh first shows a small Replace button, in the same style as the X's Remove button: the card's colors inverted, placed diagonally below the arrow, with a shadow. Tap Replace to get a new phrase; tap anywhere else to keep your text. If the arrow is near the right edge, the button opens below and to the left so it isn't cut off.

## v1.0.216
The name and version line at the bottom of the page is quieter again: halfway between the faint look of v1.0.204 and the full dark blue of v1.0.214. It is slightly see-through dark blue, a touch smaller at 12.5 pixels, so it is readable without standing out.

## v1.0.215
The label on the mnemonic card is flipped: the word count ("12 WORDS") is on top and MNEMONIC is under it. The dropdown arrow sits beside the two lines together, centered on both, instead of beside the word count alone, and a tap anywhere on the two lines or the arrow opens the word-count choices.

## v1.0.214
The name and version line at the bottom of the page is now clearly readable: still small, at 13 pixels, but in full dark blue instead of a faded one. The hint in the empty box now reads "Type or paste a phrase, a BIP39 mnemonic or a private key, or GENERATE a new one.", with GENERATE in capitals to match the link.

## v1.0.213
The card labels are in capitals: PHRASE on the top card, MNEMONIC on the 12-word card, and the word-count choices read 12 WORDS, 15 WORDS, 18 WORDS, 21 WORDS and 24 WORDS. The GENERATE link in the empty box is in capitals as well, and so are the labels for a pasted mnemonic or private key, so they match.

## v1.0.212
The QR code and the address on the wide address cards are centered now. The picture used to keep a fixed space for the text, so a short address left a wider gap on the right. Now the picture is cut to fit the address, so the space from the card's left edge to the QR equals the space from the end of the address to the card's right edge, on any screen width. The address is now always split into 4 rows of about equal length, with the text as big as fits so the block of text is about as tall as the QR, and it sits centered beside it.

## v1.0.211
The strength bar now aims at the strength of the number of words you chose, not always 128 bits: 12 words 128 bits, 15 words 160, 18 words 192, 21 words 224 and 24 words 256. The bar, the "about N of M bits" count and the Weak, Fair, Good and Strong wording all follow the target, and they update at once when you change the number of words, without touching any card's color.

## v1.0.210
You can now paste a private key into the top box. The page spots two kinds: a WIF key for Bitcoin, Litecoin, Dogecoin or Dash (it starts with 5, K, L, T, 6, Q or 7 and its checksum must match), and a raw key of 64 hex characters, with or without 0x in front. A pasted key has no mnemonic, so the 12-word card is hidden. The label says "Your pasted Bitcoin private key" (or the coin it belongs to, or just "private key" for hex), a short note explains it, and each coin you show gets one address card with that key's own address on it. Everything is worked out on the page and the key is not sent anywhere. An older uncompressed WIF key gets a note that an old wallet may show a different address for it. The hint now reads "Type or paste a phrase, a BIP39 mnemonic or a private key, or tap Generate to get one." Anything that isn't a valid key or mnemonic is still treated as a phrase.

## v1.0.209
The strength bar that shows while you type ("Fair, keep typing...") now fills in the card's own text color, a shade of the base blues, instead of red, orange and green, and its empty part is a faint tint of the same color. It reads on light and dark cards alike. The words under it still say how strong the phrase is.

## v1.0.208
Typing, pasting or editing in the top box no longer changes any card's color. The mnemonic and the addresses still update as you type, but every card keeps its color. Colors change only when you tap Generate or the refresh arrow (all the cards) or change the number of words (only the mnemonic card and the address cards).

## v1.0.207
Tapping into the top box to type now gives it a lighter inside, so it plainly reads as a text field, instead of an outline around it: a whitish area on a light card and a faint light area on a dark card. When you stop typing, the card goes back to one solid color. The link in the empty box says "Generate" again, and the hint reads "Type or paste a phrase or a BIP39 mnemonic, or tap Generate to get one."

## v1.0.206
The link in the empty box now says "Random phrase" instead of "Generate", and the hint reads "Type or paste a phrase or a BIP39 mnemonic, or tap Random phrase to get one."

## v1.0.205
The empty box's hint now ends "or tap Generate to get a random poem": "Type or paste a phrase or a BIP39 mnemonic, or tap Generate to get a random poem."

## v1.0.204
The name and version line at the bottom of the page is a little easier to see: still small and quiet, but slightly bigger and darker on the light blue page.

## v1.0.203
A card that refreshes now always gets a different color from the one it had. On refresh or Generate, the phrase card and the mnemonic card each pick a new color, never their old one and never each other's. When the word count changes, the mnemonic card changes color while the phrase card keeps its own. The address cards shift to new colors on every refresh, and the first one never matches the mnemonic card. Light or inverted is still chosen at random on top of the new color.

## v1.0.202
Changing the number of words (say from 15 to 18) no longer touches the phrase card: it keeps its text and its color, with no animation. Only the mnemonic card and the address cards below it change. The phrase card now changes color only when the phrase itself changes.

## v1.0.201
Refresh and Generate now change the screen once. Before, the new phrase appeared, then a moment later the card changed color when its mnemonic was ready, and that redrew the phrase so its lines animated in a second time. Now the top card takes its new color in the same moment as the new phrase, and the phrase is not redrawn while its text stays the same.

## v1.0.200
Changing the number of words (12, 15, 18, 21 or 24) now happens at once, with no confirm, and the phrase in the top box stays exactly as it is, whether you typed it, pasted it or made it. Only the mnemonic and its addresses are worked out again at the new length; pick the old number to get the old mnemonic back. Before, a made phrase was replaced by a new one, and the small confirm button was cut off to "Ch". A pasted BIP39 mnemonic keeps its own number of words, so the count can't be changed for it. In the empty box, the big dice is replaced by the word "Generate", underlined like a link in the card's text color, with no box around it, and the hint now reads "Type or paste a phrase or a BIP39 mnemonic, or tap Generate to make one." (a pasted mnemonic was already used as it is; pasted private keys are not handled yet, so the hint leaves them out).

## v1.0.199
While the top box is empty, a big dice sits in the middle of it, under the hint. It is drawn in the card's text color with thin lines like the other icons, and tapping it makes a random phrase. The small refresh arrow in the corner shows only once there is text in the box, typed, pasted or made, and the dice goes away then. The hint now reads "Type or paste a phrase to turn it into a BIP39 mnemonic, or tap the dice to make one."

## v1.0.198
Changing the number of words in the 12-word card no longer covers the screen with a "Remove everything?" card. A small button appears just below and to the right of the dropdown, in the same style as the one by the X: the card's own colors inverted, with a drop shadow. It says Change, because a new count replaces the words rather than just removing them. Tap Change to switch, or tap anywhere else to keep the current count.

## v1.0.197
The coin address cards are wide now instead of tall. The QR code is smaller and sits on the left, with a clear margin of four squares around it so phones can still scan it, and the address runs in a few lines of monospace text to its right, as big as fits. The coin picker, Copy and Share stay along the top. A card is now roughly two and a half times as wide as it is tall, like the phrase and seed cards, and a long press still saves or shares the picture of the card.

## v1.0.196
The top card is one solid color all the time now, including when it is empty. The lighter text-field area with its outline and inner shadow (added in v1.0.171) is gone, on light and dark cards, empty, filled or while typing. The greyed hint still shows where to type.

## v1.0.195
The lines of the phrase sit further apart: a little more space within a wrapped line and clearly more space between one line and the next, both when the phrase is shown and while you type in it.

## v1.0.194
The label in the top box now says just "Phrase" instead of "Your poem", the refresh arrow's label says "Generate a phrase", and the word-count question says "a new phrase". In the 12-word card, the label is now two lines, "Mnemonic" with the word-count dropdown under it ("12 words", "24 words" and so on), so on a phone it no longer runs into the Copy icon. The words start a little lower to make room.

## v1.0.193
Fixes two problems from the last few versions. On opening the page, the poem box was short with empty light blue space under it: moving the title to the bottom left the box in a row sized to its contents, because an older three-row layout rule still won. The box now fills the top of the screen again, with the refresh arrow, Paste and Copy inside it. And after making a poem, the poem card showed a frame and a second color: tapping the refresh arrow, which sits inside the box, counted as working in the text field, so the field look came back. Now only typing in the box brings back that look, so the card stays one solid color after Generate.

## v1.0.192
The sparkle icon in the poem box is now a circular refresh arrow, drawn like the Paste and Copy icons. It makes the first poem and then another each time you tap it. The hint now reads "Type or paste a phrase to turn it into a BIP39 mnemonic, or tap the refresh arrow to make one."

## v1.0.191
With the title gone from the top, the empty poem box's greyed hint now says what the app does: "Type or paste a phrase to turn it into a BIP39 mnemonic, or tap the sparkle to make one."

## v1.0.190
The title "Phrase to BIP39 mnemonic" and the version number are gone from the top of the screen. They now sit at the very bottom of the page in tiny, faint letters, for testers. The poem box takes the space the title used to have.

## v1.0.189
The page background is now the base light blue, the Generate button's light color, instead of Burgundy night. The title, the version number, the status line, the coin list heading and the address dots are now the base dark blue so they read on it. So that no card melts into the page, cards in the three light blue palette colors (Glacier, Deep Blue and Indigo) are always shown inverted, dark with light text; the other colors are still light or inverted at random. The empty poem box starts dark blue. The link preview picture still shows the old background and will need redrawing to match.

## v1.0.188
Fixes the empty screen from v1.0.185. An older style rule still forced the Generate card to show, so it filled most of the screen, the poem box was squeezed to a thin strip at the bottom and the text under it ran past the bottom edge. The Generate card is now really hidden, so the empty screen is just the title and the poem box filling the top, with the sparkle icon in it.

## v1.0.187
The empty poem box's hint is shorter: "Paste your phrase, or tap the sparkle to make one." It stays greyed out.

## v1.0.186
The empty poem box's hint is greyed out and lighter, so it reads as a hint rather than as text, and it now says what to do: "Already have a poem or seed words? Paste them here. Or tap the sparkle to make a new poem."

## v1.0.185
The separate Generate card is gone. The poem box now fills the top of the screen by itself, and a small sparkle icon sits with its Paste and Copy icons, drawn the same way (same size, line and color). Tap the sparkle to make a poem; once there is a poem, the same sparkle makes another. The empty box says "Tap the sparkle to make a poem, or paste or type your own". The new cards appear right under the poem box, so the page no longer scrolls after Generate. Clearing with the X eases the box back to full height.

## v1.0.184
The 12-word card is one solid color again, light or inverted. In v1.0.180 an inverted seed card had a tinted box inside it, so it showed two colors, and its Copy and other icons were drawn in the card's own background color, so they were hard to see. Now the words sit straight on the card's color, and the icons always use the card's text color (dark on a light card, light on a dark one), the same as on the poem card.

## v1.0.183
Generate is now one motion instead of two. Before, the button shrank and the poem card appeared, and only then did the page scroll. Now the page works out where it will end up before anything moves, and the scroll runs on the same timing and the same easing as the resize, so the button slides up while it shrinks, all in about half a second. Generate another scrolls the same way.

## v1.0.182
The Remove button now appears diagonally from the X, just below it and to its right, instead of straight beside it, and it has a clear drop shadow so it plainly floats above the card.

## v1.0.181
An inverted poem card is one solid color again once it holds a poem. In v1.0.180 the poem area kept a lighter tint, so the card looked like a frame around a different colored center. Now, as on the light cards, the text-field look shows only while the box is empty or while you are typing in it.

## v1.0.180
The poem box and the seed box can now be inverted too, not only the coin address cards: each time you generate, each of them gets one of the palette colors, and about half the time it is the inverse, with the dark color as the card and the light color as the text. On an inverted card the buttons turn the card's light color with dark text, the text and word areas get a subtle lighter tint, and the Remove button next to the X still takes that card's colors inverted. The Generate button stays dark blue, as before.

## v1.0.179
The Remove button that appears next to the X now takes its own card's colors, inverted: the card's dark color as the button and the card's light color as the text. On the light blue poem card it is dark blue with light blue text, on the seed card it uses the seed card's dark and light colors, and so on for whichever color a card has.

## v1.0.178
The X on the poem box and the seed box is a plain X again, with no circle around it, now drawn exactly like the Paste and Copy icons next to it: the same size, the same line thickness, the same rounded line ends and the same full ink color (the old X was thinner and paler).

## v1.0.177
Tapping the X now shows just a small Remove button right next to it, with no question text and no Cancel button. Tap Remove to clear the poem, the 12 words and the addresses; tap anywhere else, or the X again, and nothing is removed.

## v1.0.176
The Generate animation is smooth now, and the background no longer flashes on Generate another. Before, the browser faded between two still pictures of the page, which looked jittery and made the cards' shadows blink. Now the button and the poem card really change size, easing from the old height to the new one, so the shadows stay put.

## v1.0.175
Joined-up words are out of the poem word lists, so every word in a poem is spelled only one way: bedspread and kazoo are gone, along with snowball, teacup, backpack, rainbow, notebook, sunflower, spaceship and the other things made of two words put together (313 things in 106 rhyme families now, from 407 in 125). The same goes for the line starts and joining words: at bedtime, at teatime, at playtime, at daybreak, at sunrise, at breakfast, by moonlight, in the sunshine, upstairs, downstairs, nearby, outside, meanwhile and whereas are gone. Existing phrases keep their seeds; the lists only shape new poems.

## v1.0.174
The X that clears the poem box and the seed box is a new X: a thin X inside a circle, drawn like the Paste and Copy icons, the same size and the same ink color as them.

## v1.0.173
Tapping the X no longer covers the screen with a confirm card. A small bubble opens right next to the X, asking "Remove the poem, BIP39 mnemonic and addresses?" with Cancel and Remove. Tapping anywhere else, or tapping the X again, closes it.

## v1.0.172
Generate is animated: the button shrinks and the poem card grows smoothly, and the poem's lines appear one after another. The page scrolls up to show the new cards below once the animation has finished, the same way on the first Generate and on every Generate after it.

## v1.0.171
The Generate button and the poem box are two separate cards that together fill the top of the screen with the title, in two halves of equal height, so the next card just peeks out below. They use the phone's real screen height and no longer overlap. Empty, the poem box looks like a text field: a lighter inset area with a thin outline, and a stronger outline while typing. After Generate, the button drops to about half its height and the poem card grows to show the whole poem. (A version with the button and poem box combined into one area was tried and switched off.)

## v1.0.170
The link preview's first line now reads "Turn any text into a crypto seed phrase." instead of "Turn any sentence into", in the picture and the link text. The second line stays "Open source. Works offline." The picture's address now ends in ?v=18.

## v1.0.169
Every card in the link preview picture now has its own color from the app's palette, with no repeats: the XRP card is Sage now, instead of the same Lavender as the poem card. The others stay as they were: poem Lavender, seed Glacier, Bitcoin Citrus and Ethereum dark Burgundy. The second line is back to "Open source. Works offline.", in the picture and the link text. The picture's address now ends in ?v=17.

## v1.0.168
The link preview picture is wide again, 1200 by 630 pixels, because the tall one was cropped in WhatsApp. The big text is on the left with no shadow behind it: "Phrase to BIP39 mnemonic", "Turn any sentence into a crypto seed phrase." and "Open source, works offline, stays in your browser." (also the link text) On the right, the poem card lies on top of the 12-word card, with the XRP address card peeking out behind them. Bitcoin and Ethereum address cards peek up from the bottom under the text. The picture's address now ends in ?v=16.

## v1.0.167
In the tall link preview picture, the poem card now lies on top of the 12-word card where the two overlap. bip.cards is no longer written on the picture. The coin cards under the text are rearranged: Bitcoin biggest in the middle, with Ethereum tilted to the left and XRP tilted to the right, both a little behind it. The picture's address now ends in ?v=15.

## v1.0.166
The tall link preview picture mixes the cards with the text: the poem card and the 12-word seed card sit above the title and touch it, the poem first, and the Bitcoin, Ethereum and XRP address cards sit below it, partly behind the last line. The text has a soft dark shadow so it stays readable where it crosses the cards. The arrow is gone. The poem in the picture has no commas or periods, like the app's poems. The second line is now just "Open source. Works offline.", a little bigger, in the picture and the link text. The picture's address now ends in ?v=14.

## v1.0.165
The tall link preview picture has fewer, bigger things, so it can be read in a small phone preview: a large title, the line "Turn any sentence into a crypto seed phrase." in big letters with "Open source. Works offline." under it, then the poem card with an arrow down to the 12-word seed card below it, to show that the poem makes the seed phrase. Only two coin address cards are left, Bitcoin and Ethereum, on the right, and bip.cards is large at the bottom. The preview text in the link tags is "Turn any sentence into a crypto seed phrase. Open source, works offline." The picture's address now ends in ?v=13.

## v1.0.164
The coin cards in the tall link preview picture are no longer a fan or a row. They lie scattered under the poem and seed cards, each at its own slight angle, like cards tossed on a table: Bitcoin biggest and on top in the middle, Litecoin and XRP on the left, Ethereum and Solana on the right. The picture's address now ends in ?v=12.

## v1.0.163
The link preview picture is now tall, 1080 by 1350 pixels, made for a phone screen instead of a wide desktop one. From top to bottom: the title and the two lines about what it does, the poem card and the seed card side by side, then a row of five coin address cards with QR codes, Bitcoin in the middle and in front, Ethereum and XRP beside it and Litecoin and Solana on the outside, and bip.cards at the bottom. The title, the seed card and the Bitcoin card all sit inside the middle square, in case an app crops the picture to a square. The picture's address now ends in ?v=11.

## v1.0.162
The preview line now reads "Turn any sentence into a crypto seed phrase. Open source. Runs only in your browser. Nothing is sent anywhere, and it's gone when you close the tab.", in the picture and in the link text. The coin fan's cards are closer together at the bottom (about half the gap they had), while the tops still spread enough to show each logo. The picture's address now ends in ?v=10.

## v1.0.161
The coin fan in the link preview picture is opened up a bit, about halfway between the wide fan of 1.0.158 and the tight one of 1.0.159, so it still looks like a hand of cards and every coin's logo shows. The picture's address now ends in ?v=9.

## v1.0.160
The preview line now reads "Turn any sentence into a crypto seed phrase. Open source, client side only, nothing gets saved.", in the picture and in the link text. Before, it said "a crypto wallet seed phrase" and "Open source, works offline." The picture's address now ends in ?v=8.

## v1.0.159
The coin cards in the link preview picture are now a tight fan, like a hand of cards someone holds: the bottoms of the cards meet at one point and the tops spread out just enough that each card's logo peeks out. Same order as before, Bitcoin in front, then Ethereum, XRP, Solana and Litecoin. The picture's address now ends in ?v=7.

## v1.0.158
The coin cards in the link preview picture now have the logo only once, centred at the top above the QR code, as on the app's card. The small corner logos are gone (they can come back with one switch, CORNER_LOGOS, in the picture script). The fan's coins are now Bitcoin in front, then Ethereum, XRP, Solana and Litecoin behind it, in market cap order: XRP and Solana replace Dash and Dogecoin, with their logos from the app. The picture's address now ends in ?v=6.

## v1.0.157
In the link preview picture, Bitcoin is now the front card of the fan, with Ethereum right behind it and then Dogecoin, Litecoin and Dash, in market cap order. Each coin card shows its logo centred at the top again, above the QR code, as on the app's card bar, and keeps the small logos in two corners. The picture's address now ends in ?v=5.

## v1.0.156
The coin cards in the link preview picture now look like the app's address cards: each one shows a QR code in the card's dark color with the address in two lines of small monospace text under it, and two of the five are the inverted dark kind, as in the app. The coin logo stays in two corners, like a playing card's number and suit. The fan of five cards (Dash, Litecoin, Bitcoin, Ethereum, Dogecoin) is bigger and sits under the text, and the link is now just under the description. The addresses in the picture are made up and aren't real wallets. The picture's address now ends in ?v=4. The picture now shows the site's planned address, bip.cards, in place of odotan.github.io/cards. The link preview tags still point at odotan.github.io/cards for now, because bip.cards isn't set up yet.

## v1.0.155
The poem and seed cards in the link preview picture now look like the app's own boxes: an X at the top left, the label centred at the top ("Your poem" and "12-word mnemonic" with its arrow), the Paste and Copy icons on the poem box and the Copy and Share icons on the seed box at the top right, the poem lines left-aligned in bold, and the seed words in three bold left-aligned columns, read left to right. The picture's address now ends in ?v=3 so apps fetch the new one.

## v1.0.154
The seed card in the link preview picture now looks like the app's real seed card: the words sit in rows of three, read left to right and then down, with no numbers, under the label "12-word mnemonic". Before, the picture numbered the words and ran them down in columns. The preview line now reads "Turn any sentence into a crypto wallet seed phrase. Open source, works offline.", in the picture and in the link text, instead of "a sentence you can remember", so it doesn't encourage anyone to memorise their sentence. Below the two cards there is now a fanned hand of five coin cards drawn like playing cards: Dash, Litecoin, Bitcoin, Ethereum and Dogecoin, each with the app's own coin logo in the corners where a playing card has its number and suit, and a big logo in the middle. The poem and seed cards are a little smaller to make room. The preview picture's address now ends in ?v=2, so apps fetch the new picture instead of an old saved copy.

## v1.0.153
A link to the page now shows a preview when you send it, for example in WhatsApp: a picture of a poem card and a seed phrase card on the burgundy background, with the title "Phrase to BIP39 mnemonic" and a short line about what it does. The page also has its own icon now, two pastel cards on burgundy, for the browser tab and for adding it to a phone's home screen. The pictures are in the new images folder.

## v1.0.152
The empty poem box is 200 pixels tall now, up from 180.

## v1.0.151
The empty poem box is much taller, 180 pixels instead of 110, so it looks almost full before you press Generate. When a poem arrives, the box keeps about the same height and grows a little if the poem needs it.

## v1.0.150
The Generate button's sheen is subtle again. It now uses the same faint gradient as the inverted address cards, since it is dark like them. The full card sheen from 1.0.149 was too obvious on a dark button.

## v1.0.149
The Generate button now has the same diagonal sheen as the cards: lighter at the top left, a touch darker at the bottom right. Before, it had a much fainter version.

## v1.0.148
The heading "Phrase to BIP39 mnemonic" is now light Deep Blue, the same color as the Generate button's writing and the poem box when the page opens.

## v1.0.147
The Burgundy night background has a slightly stronger gradient: a touch lighter at the top (#401621) and a touch darker at the bottom (#230B11), up from #36131C to #290E15.

## v1.0.146
The poem box and the seed box are always in the plain pastel colors now, never inverted. Only the address cards are sometimes inverted.

## v1.0.145
The cards, the poem box and the Generate button have a deeper, softer shadow, so they look lifted off the page. The address card row has more room below it so the shadow isn't cut off.

## v1.0.144
Inverted address cards really appear now. Version 1.0.140 only inverted the poem and seed boxes, because the address cards pick their colors another way. Now about half the address cards come out dark with pastel writing, with a lighter sheen like on the samples page.

## v1.0.143
The poem box now always starts as the inverse of the Generate button: light Deep Blue with dark Deep Blue writing. Each new poem still gives it a fresh palette color.

## v1.0.142
The Generate button no longer changes color. It is always the dark Deep Blue from the palette, with light Deep Blue writing. The poem box under it still takes a palette color.

## v1.0.141
The Generate button and the poem box under it now use the card palette too, from the moment the page opens. Each new poem gives them fresh colors, and like the cards they are sometimes inverted.

## v1.0.140
The share arrow on each address card now has the same thin line as the copy icon. Same shape, less bold.

About half the cards now come out in inverse colors, a dark card with pastel writing, mixed in with the pastel ones.

The dropdown arrow moved to the left. On the seed card it now sits before "12-word mnemonic", away from the copy icon, and on each address card it sits before the coin logo.

Holding a card now works on a computer too: when you let go after the flash, the picture of the card downloads. On a phone, if the share sheet is blocked, the picture downloads instead of nothing happening.

## v1.0.139
Hold your finger on an address card, or the seed card, anywhere that is not a button. After about half a second the card flashes to its inverse colors, like a screenshot flash. When you let go, the phone's save or share sheet opens with a picture of just that card. Where a browser can't share pictures, it offers to print the card instead. The phone's own long-press menu on the card is turned off so it doesn't get in the way.

## v1.0.138
The Burgundy night background now really shows. An older rule from v1.0.101 forced the slate blue background on top of everything, so the berry background in v1.0.133 and Burgundy night in v1.0.135 never appeared. That rule now uses Burgundy night.

The card colors are now the seven left after removing near-doubles: Glacier, Burgundy, Deep Blue, Lavender, Sage, Citrus and Indigo. Night Sky, Mist Blue, Soft Pink and Blush are gone.

## v1.0.137
The word "frock" (an old word for a dress) no longer appears in the poems. This only changes which poems the app suggests; it does not change the seed of any phrase.

## v1.0.136
The Only button next to each coin in the coin list is gone. You still turn coins on and off by tapping them.

Bitcoin Cash is no longer offered. The coin list is now in market cap order, roughly as CoinMarketCap ranks them, instead of A to Z: Bitcoin, Ethereum, XRP, Solana, Tron, Dogecoin, Stellar, Zcash, Litecoin, NEAR, Cosmos, Algorand, Kaspa, VeChain, Dash, THORChain.

## v1.0.135
The background is now a deep burgundy, called Burgundy night, in place of the berry color. It keeps the same very gentle top-to-bottom gradient, from a slightly lighter burgundy at the top to a slightly darker one at the bottom, so the colored cards stand out.

The address under each QR code is now smaller and split into two lines of the same length, instead of three lines. Only a very long address that would need tiny text uses three lines.

## v1.0.134
The card colors now come from Apple's palette. Eleven colors: Glacier and Burgundy (iPhone 18 Pro), Night Sky (iPhone Duo), Deep Blue (iPhone 17 Pro), Lavender, Sage and Mist Blue (iPhone 17), Soft Pink (iPhone 17e), and Blush, Citrus and Indigo (MacBook Neo). Each became a light pastel of the same shade, with dark text of that shade so the QR codes still scan. Cards still pick one at random, never the same as the card before.

## v1.0.133

- Ten new coins: XRP, Bitcoin Cash, Zcash, THORChain, VeChain, Kaspa, Solana, Stellar, Algorand and NEAR. Each has its own simple one-colour logo, with no circle.
- Paths (the ones each coin's main wallets use): XRP m/44'/144'/0'/0/0, Bitcoin Cash m/44'/145'/0'/0/0 (cash address, bitcoincash:q...), Zcash m/44'/133'/0'/0/0 (transparent t1 address only), THORChain m/44'/931'/0'/0/0 (thor1...), VeChain m/44'/818'/0'/0/0 (0x... like Ethereum), Kaspa m/44'/111111'/0'/0/0 (kaspa:q..., Schnorr key), Solana m/44'/501'/0'/0', Stellar m/44'/148'/0', Algorand m/44'/283'/0'/0'/0', NEAR m/44'/397'/0' (implicit account, the public key in hex). For later addresses, Solana, Stellar, Algorand and NEAR count up the account number, as their wallets do.
- Solana, Stellar, Algorand and NEAR use the ed25519 curve. Three files were added from the same @noble/curves 1.4.0 release the app already used (ed25519.js, abstract/edwards.js, abstract/montgomery.js, about 45 KB before compression), copied unmodified from the npm tarball, which matches npm's listed integrity; tag 1.4.0, commit a0e398489f939bc943eee074959ec5939f5353d1. Their SHA-256 hashes are in external/HASHES.sha256 and external/SOURCES.md. Keys for these four follow SLIP-10.
- Checked against published test vectors:
  - Trust Wallet wallet-core, tests/common/CoinAddressDerivationTests.cpp (private key 0x46 repeated): XRP, Bitcoin Cash, Zcash, THORChain, VeChain, Solana, Stellar, Algorand and NEAR addresses all match.
  - rusty-kaspa, crypto/addresses/src/lib.rs tests: both Kaspa address vectors match.
  - SLIP-10 ed25519 test vector 1 (master key and m/0'): match.
  - Stellar SEP-0005 test 5 (abandon x11 about, m/44'/148'/0'): GB3JDWCQJCWMJ3IILWIGDTQJJC5567PGVEVXSCVPEQOTDN64VJBDQBYX, match.
  - Solana for abandon x11 about at m/44'/501'/0'/0' gives HAgk14JpMQLgt6rVgv7cBQFJWFto5Dqxi472uT3DKpqk, the widely published address for that phrase; XRP gives rHsMGQEkVNJmpGWs8XUBoTBiAAbwxZN5v3.
- The app's background is now berry (option 8), with a very subtle gradient from a slightly lighter berry at the top to a slightly deeper one at the bottom. The phrase card, the seed card and the address box have a soft shadow so they stand out on it.
- Every coin's address now comes from one shared function in js/page.js, so the phone app and the full generator always agree.

## v1.0.132

- The share button has a new icon: a hollow forward arrow with a curved, pointed tail, like WhatsApp's forward icon (option 6).

## v1.0.131

- Poems still follow one subject the whole way, but it isn't always a named person any more: sometimes it's an animal ("the cockatoo ... its grandpa"), and the first line can open with a time ("On Tuesday", "At daybreak") instead of a name.
- The coin list has an Only button beside each coin. Tap it to show just that coin; every other coin's card is turned off.
- Samples (one each, to save credits):
  - 12 words: "At daybreak Daniel laughs at a sparkly striped lane / And his playmate points at a rosy plane / ..."
  - 24 words: "On Tuesday the cockatoo loves a fuzzy cheerful tidy golden baguette / Meanwhile its grandpa likes a neat sparkly purple jet / ..."

## v1.0.130

- The coin list has no Done button any more. Cards turn on or off the moment you tap a coin, and tapping outside the list closes it.

## v1.0.129

- The coin list is now a checklist called Coins to show. Each coin has a checkmark on the right; tap a coin to turn its card on or off, and tap Done to close. Nothing gets swapped out, and the last coin can't be turned off. The pins, Add a coin and Remove this coin are gone.

## v1.0.128

- Each coin in the coin list now has a pin on the right. A filled pin means that coin has its own address card. Tap the pin to pin a coin (adds its card) or unpin it (removes its card). Tap the coin's name or logo to switch this card to that coin instead.

## v1.0.127

- Ethereum's logo is now solid (filled), option 3, instead of the thick outline.

## v1.0.126

- Dogecoin has a new logo: the heavy block D from the official Dogecoin logo, with no circle (option 14).

## v1.0.125

- Dash has a new logo, a slanted D with a dash through it (option 1), so it no longer looks like Dogecoin's. Dogecoin keeps its thin Ð.

## v1.0.124

- In the coin list, Remove this coin (with a minus) now comes first, then Add a coin (with a plus), then the coins.

## v1.0.123

- In the coin list, Remove this coin now sits right under Add a coin at the top, instead of at the bottom.
- Cosmos Hub is now called Cosmos (same coin and same addresses).

## v1.0.122

- The share icon is now a box with an arrow that rises and then turns right, out of the box's open top corner, on the mnemonic card and every address card.
- The version number is now written in one place only (PAGE_VERSION in index.html). The heading at the top of the app had its own hand-typed copy, which is why it still said 1.0.121; it now fills in from PAGE_VERSION.

## v1.0.121

- The Ethereum logo is the thicker outline again (option 2, "Outline only") instead of the thin one.

## v1.0.120

- The save icon on the mnemonic and address cards is now the share icon (a box with an arrow pointing up).

## v1.0.119

- The "12-word mnemonic" label on the second card now sits on the same line as the copy, download and X buttons.

## v1.0.118
- Tron and Cosmos Hub logos are now thin outlines (options 2 from the logo page).

## v1.0.117
- Ethereum Classic is removed from the coin list (also from generator.html, which shares js/page.js).
- Litecoin and Dogecoin logos are now thin letters (Ł, Ð). Bitcoin and Dash stay as they were.

## v1.0.116
- Tapping the coin logo on an address card opens a list card with each coin's logo next to its name (a phone's built-in dropdown can't show pictures). It has Add a coin at the top and Remove this coin at the bottom when more than one coin is shown; the current coin is highlighted.
- Ethereum's logo is now the thin outline (option 9 from the logo page).

## v1.0.115
- The coin logo (with its dropdown arrow) is back in the middle of each address card's top bar.

## v1.0.114
- Fixed: the "12-word mnemonic" label on the mnemonic card had gone invisible in 1.0.113 (the logo-only dropdown style hit it too). It shows again.
- The mnemonic words are back to the card's dark ink (1.0.113 had made them grey), and the three columns sit closer together.

## v1.0.113
- The labels ("Your poem", "12-word mnemonic") and the icons now sit at the top of the poem card, the mnemonic card and every address card, instead of the bottom. The X that clears a box moved to the top left so it doesn't sit on the icons.
- The mnemonic words line up in three neat columns, like a table.
- On the address cards, the coin dropdown shows just the coin's logo with its arrow right beside it; the coin's name is gone from the card (the list still shows names).

## v1.0.112
- The mnemonic card's label is now one dropdown that reads "12-word mnemonic", with its arrow at the end instead of between the words.

## v1.0.111
- The gradient on the Generate button is about half as strong, so it's subtler than before (the cards keep theirs).

## v1.0.110
- The Generate button is taller (140 px instead of 110) and grows with its text, so "Generate poem and BIP39 mnemonic" no longer spills out of the button on an iPhone.

## v1.0.109
- The weighted random picks in the poem (such as how many describing words a thing gets) now use the browser's secure random numbers, like every other pick. Existing phrases keep their seeds.
- The mnemonic card's label now reads "12-word mnemonic" (or 15, 18, 21, 24) on one line, without "BIP39", to make more room.

## v1.0.108
- Many more rhyming things for the poems: 407 things in 125 rhyme families, up from 42 things in 16 families. Every one is a true rhyme with the rest of its family, plain, concrete and spelled only one way, and none is a BIP39 word (most short everyday nouns already are, which is why the list stops well short of 2,000). Left out on purpose: words that sound like another common word ("hare" and "hair", "tee" and "tea"), words that sound odd after "a" ("a jam"), unpleasant words, accented or two-spelling words ("latte", "barbecue") and compounds that only repeat a shorter rhyme ("snowball" stays, "ball" isn't added).
- Bigger families are now picked more often, so every pair of rhyming words is equally likely. Each pair of lines now carries about 10 bits in its two rhyming words, up from about 6.
- Measured on two samples each: 24-word poems went from 12 lines to 10; 12-word poems stay at 6 lines.
- The names that open a poem (Ted, Jane, Paul, Sam) now rhyme with their whole family.
- Changing the word lists never changes the seed of a phrase you already have.

Sample poems:

12 words:
Here comes Ted / And his rosy quiet pink thread / Upstairs he looks at a friendly cheerful golden plum / Meanwhile his stepmother hugs a toasty purple crumb / By noon he admires a sparkly red handrail / And he points at a new lovely white quail

24 words:
Julia smiles at a cheerful yellow dock / So her grandfather looks at a spotted wok / Nearby she wants a lovely jolly white ark / As she admires a new bark / At teatime she waves at a friendly rosy purple gear / But meanwhile her stepfather remembers a sparkly reindeer / In June she sketches a quiet frosty dreamy striped telescope / But as her playmate notices a shiny tidy toasty golden slope / In the sunshine she hugs a sleepy red oar / And meanwhile she laughs at a fluffy bouncy striped boar

## v1.0.107
- Every coin row can now be removed while more than one is shown, the first one included ("Remove this coin" in its dropdown). When only one row is left, it can't be removed. Removing the first row moves the next coin up into its place.
- After you pick from a coin or word-count dropdown, the grey focus frame no longer stays around it.
- The "remove everything" popup no longer shows its title in capital letters, and no heading in the app is shown in all caps.
- Popup and note wording now says "BIP39 mnemonic" instead of "seed phrase", matching the rest of the app.

## v1.0.106
- The download button on the mnemonic card and on each address card now opens the phone's share sheet with a picture of the card (on its own colour). Where sharing a file isn't possible, it falls back to the print dialog as before.
- The coin list in each card's dropdown is now alphabetical.
- Adding a coin now starts on Ethereum (it used to pick Litecoin, the next coin in the old list order). If Ethereum is already shown, it picks the first unused coin alphabetically.
- Removed Bitcoin legacy; Bitcoin native SegWit is now just called "Bitcoin". Litecoin legacy is now just called "Litecoin" (same addresses).

## v1.0.105

- Ethereum icon redrawn as the simple monochrome wireframe: outline and facet lines traced on the official Ethereum logo's exact geometry, so its proportions match the real logo.

## v1.0.104

- The QR code and address on each address card no longer have their own flat-colour background, so they sit directly on the card's shaded colour with no visible edges. The picture behind them is now transparent; printing still puts it on white.

## v1.0.103

- The seed card's label now says "BIP39 mnemonic" (was "BIP39 seed phrase"), to match the title and button.

## v1.0.102

- Bitcoin icon now uses the shape of the official Bitcoin logo's B (the public-domain logo path, slanted, with its two strokes above and below), in one colour, instead of a hand-drawn B.

## v1.0.101

- Background changed again: dark but not black, a deep slate blue (#272c3b), instead of the pale lavender. Text and page dots on it are light again; card shadows are deeper so the cards still lift off the page.

## v1.0.100

- Page background is now a soft pale lavender instead of near-black, lighter than every card so the cards and their shadows stand out; title, version, status and page dots use dark ink. Card shadows are a little deeper and tinted to match.

## v1.0.99

- The big button now says "Generate poem and BIP39 mnemonic" (was ".. seed"). The seed card label is unchanged.

## v1.0.98

- The big blue Generate button's diagonal shade is much softer, so it no longer starts almost white on the left. The other cards keep their shade.

## v1.0.97

- Title is now "Phrase to BIP39 mnemonic" (was "Phrase to BIP39 seed"): in BIP39 the words are the mnemonic and the seed is the number made from them.

## v1.0.96

- "+ Add a coin" is now the first choice in the coin dropdown, not the last.
- Bitcoin icon redrawn as the Bitcoin logo's B: a bold B leaning right with two short strokes above and two below, not the ₿ font glyph.
- Ethereum (and Ethereum Classic) icon is now a monochrome wireframe: outline and facet lines only, no shaded faces.
- Each pastel card (phrase, seed, address cards, Generate button) has a slight diagonal colour shade and a soft shadow for a 3D look; printing stays flat.

## v1.0.95

- Coin symbols are bigger. The Bitcoin B now leans like the Bitcoin logo, and Ethereum is a see-through faceted diamond drawn in the card's ink at different strengths, not a solid shape. Still one colour per card.

## v1.0.94

- More coins: the coin dropdown on each address card now has "+ Add a coin", which adds a new row of address cards under the last one. Each row has its own coin and its own page dots; changing the coin on a card changes only that row. Added rows also have "Remove this coin". The first row stays Bitcoin by default.
- Each card shows a one-colour coin symbol in the middle of its bottom bar, in the card's own ink colour, so it adds no new colours: the Bitcoin B for Bitcoin, and a matching symbol for the other coins. These are our own simple drawings and characters, not copied logos.
- CSS for the address cards now uses classes (.a_addrs, .a_dots) so added rows look the same as the first.

## v1.0.93

- The title is now "Phrase to BIP39 seed", so it fits on one line on a phone.
- In the seed box, the word-count dropdown sits on its own line above "BIP39 seed phrase", so the label no longer runs over the copy and save icons on an iPhone. The seed box has a little more room at the bottom for the two lines.

## v1.0.92

- Fixed: choosing a new word count and pressing Remove now gives that number of words. Before, the screen refresh put the dropdown back to the old count while the card was open, so Remove made 12 words again.

## v1.0.91

- The title now reads "Phrase to BIP39 seed generator", in the browser tab too.
- The big button says "Generate poem and BIP39 seed", and after the first press "Generate another". Clearing everything puts the first label back.

## v1.0.90

- The title "Phrase to seed generator" is centred at the top.
- Removed the circular-arrow Start over button next to the title, since the X buttons now clear the poem and seed.

## v1.0.89

- The title at the top of the screen now reads "Phrase to seed generator", and so does the browser tab.

## v1.0.88

- Before anything is wiped, a card asks "Remove everything?" with Cancel and Remove. It looks like the app's cards: pastel blue, ink text, rounded corners. It comes up for the poem box's X, the new X on the seed box, and the word-count dropdown when there is already a poem or seed. Cancel on the dropdown puts the old count back. With nothing on screen there is no question.
- New X at the top right of the seed phrase box, shown only while there is a seed. It clears the poem, seed and addresses, like the poem box's X. Flag SEED_CLEAR_BUTTON in index.html.

## v1.0.87

- A little more space between the poem's lines: the gap under each line goes from 0.38 to 0.55 of the text size. Display only.

## v1.0.86

- An X button at the top right of the poem box empties it. It shows only while the box has text, clears the seed and addresses with it, and turns the button back to "Generate poem". Flag CLEAR_BUTTON in index.html.

## v1.0.85

- The seed box label ("12 words" dropdown and "BIP39 seed phrase") is centred on the icon line again, as it was before v1.0.82 put it on the left (it lost its centering). The dropdown also lost its leftover box styling so it sits in line with the text.

## v1.0.84

- Removed the name Molly. It left the names list in dictionaries/story.js and the name rhymes in dictionaries/rhymes.js; trolley and holly stay as things that rhyme with each other.

## v1.0.83

- Fix: v1.0.82 left out a comma in dictionaries/rhymes.js, which broke the rhyme list and gave "cannot read properties of undefined" on Generate.

## v1.0.82

- Word-count dropdown in the seed box: on the line with the icons, on the left, "12 words" (or 15, 18, 21, 24) followed by "BIP39 seed phrase". Changing it with a generated poem makes a new poem of the right strength; with typed text it keeps the words and gives a seed of the new length. With a pasted seed phrase it shows that phrase's length. Flag SEED_COUNT_PICK in index.html.
- Rhymes: no more rhyming a word with a longer word that contains it. Dropped windmill, pancake, teapot, scarecrow, rainbow, magpie, firefly, raincoat, and the house/lighthouse pair; mill now rhymes with quill and grill. Windmill also left the place list. Change in dictionaries/rhymes.js and dictionaries/places-and-times.js.

## v1.0.81

- Pasted seed phrase: if everything in the poem box is 12, 15, 18, 21 or 24 words from the BIP39 list, the app uses those words as the seed phrase itself (not as a poem), shows them in the seed box and works out the addresses from them. The poem box label changes to "Your pasted seed phrase". A note under the seed says whether the checksum is valid; if not, it warns that most wallets will refuse it, and the addresses are still worked out from the words. Flag PASTED_SEED in index.html.
- Adjectives: each thing now gets one, two, three or four adjectives, with chances 20%, 30%, 30% and 20%. One is a feeling or a colour; more is feelings followed by a colour. Change in js/page.js (poemAdjectives).

Samples:

> A rhyme for Ted / who loves a jolly new white sled / On Sunday he sings of a lovely bouncy twinkly red lamb / as he likes a cheerful snowy toasty purple clam / At the fair he remembers a big tidy dreamy golden shawl / and he shows us a sleepy striped waterfall

> A rhyme for Ted / with a quiet sleepy sparkly spotted bed / At playtime he sees a dreamy tidy frosty golden bell / meanwhile his grandmother finds a shiny fuzzy striped well / At bedtime with his classmate he picks a comfy new big purple mill / but meanwhile he admires a white windmill

## v1.0.80

- More adjectives: most things in the poem now get two (a feeling and a colour), not one. Change in js/page.js (poemAdjectives weights 1,1,3).
- Run-on feel: the second line of each rhyming pair now starts in lowercase, so the pair reads as one sentence carried over two lines. Display only (flag RUN_ON_PAIRS in index.html); seeds don't depend on capitals.

Samples:

> Meet Sam / with a white clam / By noon he shows us a fluffy golden mat / as he laughs at a striped rat / At dusk with his babysitter he sketches a cheerful red sled / but he draws a new bed / At the fair with his grandpa he sees a sparkly twig / meanwhile he thinks of a purple wig

> Cheers for Paul / who looks at a lovely hall / At bedtime he wants a bouncy striped moat / and so he shows us a purple raincoat / Yesterday he likes a red lighthouse / as he dreams of a dreamy golden house / At supper he loves a comfy white trolley / and meanwhile his grandmother points at a frosty spotted holly

## v1.0.79

- The seed phrase now shows in rows of three words: four rows for 12 words. Copy still gives the words on one line with single spaces.

## v1.0.78

- The "Your poem" and "Your BIP39 seed phrase" labels only show once their box has something in it.

## v1.0.77

- The "Your poem" and "Your BIP39 seed phrase" labels are now centred on the line with the icons.

## v1.0.76
- Labels on the same line as the icons: "Your poem" in the poem box and "Your BIP39 seed phrase" in the seed box, bottom left.

## v1.0.75
- In a first line that runs on, the friend or relative now comes before "he" or "she", so the rhyming word still ends the line ("At noon with his schoolmate he loves a friendly snail / And as he dreams of a quiet pail"). Change in js/page.js. Seeds of existing phrases are unchanged.
- Samples:
  - Here comes Sam / With a striped lamb / At noon with his schoolmate he loves a friendly snail / And as he dreams of a quiet pail / Nearby with his grandpa he paints a sleepy mill / Till he finds a neat windmill / At the fair he likes a cheerful red rainbow / As he shows us a jolly crow
  - Cheers for Sam / With a purple lamb / On Sunday he looks at a sleepy snail / Meanwhile he remembers a golden nail / At dusk he smiles at a jolly white dot / And meanwhile his godmother admires a twinkly red pot / At the fair with his godfather he likes a shiny mill / As he dreams of a spotted windmill

## v1.0.74
- Cleaner poem words: dropped jam and ham (Sam now rhymes with lamb and clam), and dropped describing words that sound odd on things: proud, curious, cuddly, giggly, bubbly, wonderful, smiley, perky, grand. Change in dictionaries/rhymes.js. Seeds of existing phrases are unchanged.
- Samples:
  - Cheers for Jane / And her red lane / On Saturday she smiles at a frosty spotted tie / While she paints a cheerful pie / On Friday she likes a neat trolley with her stepfather / So she waves at a fuzzy holly / Yesterday she loves a golden well / But as her teacher picks a purple bell
  - We cheer for Jane / Who waves at a fluffy chain / Upstairs she sings of a frosty lamb / Whereas she hugs a tidy red clam / At sunrise she picks a dreamy bed / As her babysitter points at a friendly sled / On the porch she loves a bouncy bell / And so she dreams of a new well

## v1.0.73
- Poem lines vary in length: each rhyming pair now picks one of three shapes at random (the friend or relative in the second line as before, in the first line as a longer run-on line, or in neither so both lines stay short), so the poem no longer goes short, long, short, long. The shape is a counted random choice, so it adds to the poem's strength. Change in js/page.js. Seeds of existing phrases are unchanged.
- Samples:
  - Helen remembers a snowy white jug with her teammate / But as she admires a sleepy bug / Upstairs she sketches a dreamy red mill / And as she draws a smiley golden windmill / At sunrise she shows us a sparkly purple rat with her godfather / And yet she laughs at a rosy mat
  - We cheer for Molly / With a golden holly / At teatime she points at a big red hall / Meanwhile she looks at a fuzzy waterfall / At the fair she dreams of a sparkly sled / And meanwhile she wants a tidy bed

## v1.0.72
- No blank line between the rhyming pairs: the poem now shows as one block of lines. The seed is unchanged.

## v1.0.71
- No indent after all: the rows of a line that wraps sit tight together, and there is a small gap between real lines, so a wrapped line reads as one line.

## v1.0.70
- The poem now shows each line with a hanging indent: when a line is too long and wraps, the wrapped part is indented, so it no longer looks like a new line. Tap the poem to edit it as plain text; the seed is unchanged.

## v1.0.69
- Hid the horizontal scroll bar under the address cards; the page dots show where you are.

## v1.0.68
- Removed the big gap between the phrase card and the seed card on desktop: the top section no longer reserves most of the screen height.

## v1.0.67
- Removed the name Rita from the names list (dictionaries/story.js).

## v1.0.66
- When the browser won't let the page read the clipboard (seen in Brave on iPhone), the Paste icon now just puts the cursor in the phrase box instead of selecting it, so the full edit menu no longer pops up.

## v1.0.65
- The old text Paste, Copy and Print or save buttons are gone from the page itself: the phrase and seed boxes now start with their small icons, so the text buttons can never show.

## v1.0.64
- The app screen stays hidden until its layout is set up, so the old plain Paste and Copy buttons no longer flash on load or refresh. If the script fails, the screen shows anyway after 2.5 seconds.

## v1.0.63
- Fix: the page dots were drawn dark on the dark background, so they couldn't be seen. They're light now.

## v1.0.62
- Page dots under the address cards show which card you're on. Tap a dot to jump there; the first dot always goes back to the first card.

## v1.0.61
- Address cards: the coin and address type picker moved to the bottom bar, left of the copy and save icons. It has no box of its own now, so the whole card is one colour, with a down arrow to show it's a dropdown.

## v1.0.60
- Poems now show a blank line after every rhyming pair. Before, a poem was only split once into two halves, so a 6-line poem showed 4 lines, a gap, then 2 (no gap after "snowflake"). Display only: the seed is the same.

## v1.0.59
- The Generate poem button is less tall, the same height as the empty phrase box below it: 110px, was 200px. Same width. It keeps the same size after the first press, so its label does not move.

## v1.0.58
- Address cards: Copy and Print or save are now icons at the bottom right of each card (Copy shows a tick when it works).
- The "BTC address 1" style title is gone from each card picture.
- Fixed: tapping the save icon on the seed card now opens Print or save (the tap landed on the icon, not the button).

## v1.0.57
- On the seed card, the printer icon is now a save (download arrow) icon. It still opens Print or save.

## v1.0.56
- 1.5 times more space between cards stacked one above the other (27px, was 18px).

## v1.0.55
- Smaller gap between the address cards (10px, was 24px), so the edge of the next card shows at the side of the screen. Cards stay as wide as the cards above.

## v1.0.54
- Seed phrase card now matches the phrase card: no "12-word seed phrase" title, one colour for the whole card, and Copy and Print or save as icons inside it at the bottom right (Copy shows a tick when it works). One switch (SEED_ICONS_IN_BOX) turns the icons off.

## v1.0.53
- About 1.5 times more space around the cards: 24px at the sides (was 16px) and 18px between cards (was 12px).
- The address cards (Bitcoin native SegWit and the rest) are now exactly as wide as the cards above them.

## v1.0.52
- Removed the "natural language phrase" title from the phrase card.
- The phrase card is now one colour: the text box no longer has its own lighter tint.

## v1.0.51
- The Generate poem / Another poem label no longer moves on the button after the first press: the button keeps its size and the label stays centred. The page scrolls so a strip around the label stays in view.

## v1.0.50
- After Generate poem, the page scrolls up so only the "Another poem" label at the bottom of the button stays in view and the phrase card fills almost the whole screen. You can still tap the label. One switch in the code (SCROLL_AFTER_GENERATE) turns this off.

## v1.0.49
- Paste and Copy are now small icons inside the phrase box, at the bottom right. Copy shows a tick for a moment after copying. One switch in the code (ICONS_IN_BOX) brings the two buttons back.

## v1.0.48
- Generate poem is back outside the cards, above the natural language phrase card, so it keeps its own dark blue while the cards change colour. The phrase box stays below Paste and Copy.

## v1.0.46
- In the 12-word seed card, Copy and Print or save now sit below the title and above the seed words. Nothing else changed.

## v1.0.45
- Rolled back v1.0.43 and v1.0.44. The seed card is back to exactly how it was in v1.0.42.

## v1.0.44
- Undid the shared background from v1.0.43: the seed card picks its own colour again, as before. The new layout stays.

## v1.0.43
- The 12-word seed card now matches the phrase card: title on top, then Copy and Print or save, then the seed words. It also takes the same background colour as the phrase card.

## v1.0.42
- The phrase box now sits below Paste and Copy. One switch in the code (TXT_BELOW_BUTTONS) puts it back above them.

## v1.0.41
- Generate poem now sits inside the natural language phrase card, above Paste and Copy, at about three times their height. One switch in the code (GO_IN_CARD) puts it back on top.

## v1.0.40
- The phrase box placeholder now reads "Generate, paste or type your phrase".

## v1.0.39
- The phrase box placeholder now reads "Paste or type your phrase".

## v1.0.38
- Card titles are lower case and centred: "12-word seed phrase" on the seed card, and a new "natural language phrase" title on the phrase card.

## v1.0.37
- Dictionary: removed "mole" (and its rhyme pair with bowl and the name Joel), "nightfall" (now "at night" / "by night"), and "fall" (leaves no longer fall; "the snow begins to fall" removed).

## v1.0.36
- The edges of the next and previous address cards now peek in at the sides of the screen: the strip runs edge to edge, cards are slightly narrower and centred, with a thin gap.

## v1.0.35
- Address cards are now full width, the same size and corners as the phrase and seed cards above.

## v1.0.34
- The address cards stand on their own: removed the swipe/long-press hint and the coin dropdown row above the cards (each card has its own coin picker), and no box behind them.

## v1.0.33
- The strength meter shows only while the phrase is too weak (under 128 bits), asking you to keep typing. It hides once the phrase is strong enough, so generated poems never show it.

## v1.0.32
- The Generate poem button swaps its colours: a dark blue block with light blue text.

## v1.0.31
- The start-over icon is now a thin circular arrow with no background.
- A strength meter under the phrase: a coloured bar (red Weak, orange Fair, yellow Good, green Strong) with an estimate in bits. A generated poem shows its exact count; a typed phrase gets a cautious guess. The stretch adds about 17 bits. The seed itself is unchanged.

## v1.0.30
- A start-over icon next to the version number reloads the app to its first, empty screen, with the button back to "Generate poem".

## v1.0.29

- The Generate poem button is now one plain pastel block with no frame or border around it, matching the cards below.

## v1.0.28

- Removed the BIP39 dropdown. Poems never use words from the BIP39 list now.
- Removed words spelled differently in American and British English: neighbor (and neighbors, neighborhood), gray, favorite, colorful, harbor, theater, traveler, travels. Also cozy.

## v1.0.27

- Removed the "Random poem" and "Addresses" headings.
- The button now reads "Generate poem", then "Another poem".
- The coin dropdown is now at the top of each address card; changing it on any card changes them all.

## v1.0.26

- The big coloured box behind the address cards is gone. Each address card now stands on its own against the dark background, so you see the gap and the next card.

## v1.0.25

- Each address is now its own card in its own colour, with rounded corners and a shadow. One swipe slides one whole card over to show the next; more cards keep loading as you swipe, and you can swipe back. Cards snap to the centre, with the edge of the next card showing.

## v1.0.24

- The poem now looks like a poem: each line on its own line, and a blank line splitting it into two verses. The seed doesn't change: spaces and new lines are all tidied to one space before hashing.

## v1.0.23 (2026-12-18)
- The rhyming poem is now always on, and its checkbox is gone. Every suggested phrase is a poem.
- Some poems open on a person's name and rhyme with it ("Meet Paul  Who draws a pink hall", "Here comes Jane  And her comfy chain"). Names come from the plain English list. The name is one of the random choices, so the poem keeps its full entropy.
- Poem lines are kept apart by a double space, with no line breaks. The normaliser turns any run of spaces or line breaks into one space, so one space, two spaces or a new line gives the same seed (checked).
- Names and the first word of each line now start with a capital. With Case sensitive off (the default) the phrase is lowercased before hashing, so capitals give the same seed as all lowercase (checked).
- Words that are easy to misspell or have two spellings are gone: daffodil, apricot, the joined words (flowerbed, dollhouse, lunchbox, mailbox, ponytail, milkshake, ladybug and others), the bear rhymes and "cozy". Each rhyme family still has two to five words.
- Allow BIP39 words is now a dropdown at the top of the blue card, in the coin picker's style: "BIP39 words allowed" (default) or "No BIP39 words". Picking an option makes a new poem.
- More time words, feeling words and joining words, so a 24-word poem no longer repeats a word.

Five 12-word samples:
1. "Michael sketches a proud purple tie  But meanwhile his playmate hugs a smiley firefly  In the sunshine he shows us a giggly red well  And so his tutor picks a golden bell  At bedtime he spots a dreamy striped mole  And as his grandpa finds a shiny bowl" (128 bits)
2. "David waves at a grand hall  But meanwhile his godfather laughs at an old waterfall  At teatime he remembers a neat pot  And as his schoolmate points at a fuzzy striped teapot  Downstairs he loves a shiny ham  And so his grandfather spots a bouncy jam" (128 bits)
3. "Lucy sketches a quiet bed  Just as her schoolmate looks at a fuzzy sled  At dusk she admires a sparkly moat  And so her stepfather loves a friendly coat  By noon she remembers a fluffy white bow  But as her teammate thinks of a wonderful spotted scarecrow" (128 bits)
4. "Meet Paul  With an orange shawl  Yesterday he picks a spotted mole  While his auntie dreams of a cheerful red bowl  By noon he admires a neat moat  And yet his classmate sees a new coat  At playtime he wants a purple windmill  And so his stepfather likes a quiet mill" (131 bits)
5. "Craig waves at a new bowl  Whereas his grandmother thinks of a white mole  Downstairs he spots a silver mill  But as his godfather looks at a perky golden windmill  At sunrise he sees a snowy red shawl  While his grandfather admires a toasty spotted snowball" (131 bits)

Five 24-word samples:
1. "Nora notices a little striped waterfall  And soon her godmother shows us a twinkly hall  At supper she likes a golden plane  Meanwhile her nanny sees a red chain  On Friday she remembers a spotted house  And her godfather sketches a quiet lighthouse  At bedtime she finds a lovely cupcake  While her grandfather wants a white pancake  On Tuesday she paints a frosty bed  And meanwhile her playmate picks a bubbly sled  At dusk she dreams of a tidy mill  Whereas her auntie sings of a friendly windmill  By noon she laughs at a perky pail  And yet her neighbor hugs a purple snail" (260 bits)
2. "We cheer for Sam  Who paints a perky green lamb  At the park he sees a wonderful snowball  Till his playmate looks at a jolly hall  At nightfall he finds a red jug  But his grandfather loves a white bug  On the porch he laughs at a golden pot  And so his stepfather spots a twinkly purple dot  At dusk he admires a bouncy mat  And his teammate points at a rosy spotted bat  Upstairs he notices a quiet striped moat  And yet his godmother shows us a neat coat  At teatime he draws a fuzzy magpie  But as his nanny dreams of a tidy pie" (258 bits)
3. "Meet Joel  Who sings of a magic bowl  On Monday he paints a proud red snowball  And yet his playmate remembers a tidy spotted shawl  On Sunday he smiles at a snowy teapot  And so his neighbor laughs at a cuddly dot  On Saturday he shows us a neat windmill  But as his godmother spots a new mill  By noon he thinks of a rosy rake  While his teacher wants a perky white cupcake  On Friday he likes a bubbly coat  But his stepmother looks at a giggly raincoat  At nightfall he picks a grand bat  And meanwhile his godfather finds a fuzzy purple rat" (261 bits)
4. "Martha brings home a merry snail  Meanwhile her nanny finds a golden pail  At last she picks a cheerful plane  So her schoolmate sees a red lane  At the fair she shows us a wonderful white moat  And as her babysitter points at a tidy raincoat  Yesterday she hugs a striped teapot  And so her grandmother sketches a comfy pot  In May she paints a rosy windmill  Till her neighbor draws a purple mill  On Friday she admires a neat bowl  Whereas her stepfather laughs at a spotted mole  At bedtime she notices a fuzzy white shawl  And meanwhile her tutor thinks of a new snowball" (263 bits)
5. "Here comes Jane  And her comfy chain  On the porch she wants a magic bug  Just as her teacher laughs at a neat jug  At playtime she sketches a giggly lamb  And meanwhile her schoolmate paints a spotted jam  On Friday she hugs a new red bell  And as her stepmother shows us a fuzzy white well  On Saturday she draws a snowy purple wig  Till her nanny loves a toasty twig  At sunrise she waves at a sparkly golden tie  As her teammate notices a striped magpie  On Monday she smiles at a grand shawl  So her stepfather sings of a twinkly red hall" (258 bits)

## v1.0.22 (2026-12-18)
- Allow BIP39 words and Rhyming poem are now two small checkboxes in a row at the top of the blue card, above Generate, in the same style as the coin picker.
- Each address card now has Copy beside Print or save. Copy puts that address on the clipboard. No seed changes.

## v1.0.21 (2026-12-18)
- A suggested phrase is now two sentences: the scene, then a short conclusion that starts on its own ("by supper the choir sings", "in the end she decides to start a band"). The two sentences are kept apart by a double space and no full stop. The normaliser turns any run of spaces into one, so one space or two gives the same seed. A 24-word phrase that needs more scenes gives each extra scene its own sentence, before the conclusion.
- New Rhyming poem toggle under Allow BIP39 words, in the same style. It makes a poem of rhyming pairs of lines, each line on its own line. A line break also counts as one space, so the poem typed on one line gives the same seed. Rhymes carry fewer bits, so a 12-word poem has about eight short lines. Rhyme words are plain and are never BIP39 words.
- A main verb is no longer used twice in one phrase.
- Fixed: turning Allow BIP39 words on or off rebuilt the phrase behind the scenes but left the old one in the phrase box. The box now shows the new phrase.
- Word lists only shape suggested sentences, so no seed of an existing phrase changes.

Five 12-word samples:
- on a quiet wednesday afternoon liam and jessica are calling to a lovely playful gray tiger opposite enormous meadows with their bunny peeking out as the gardens are blooming while their auntie rings a bell and their godmother brings biscuits  so the bonfire glows and shortly afterwards the guests sit down as the evening glows with kindness
- on saturday dave and walter are lifting a timeless red rowboat in front of a dreamy sweeping weathered jetty with their piglet sitting nearby as the tulips are blooming while their neighbor joins in  by supper the choir sings and afterwards everyone cheers as the candles shimmer everywhere
- in the deep shade liam and jonah are polishing a precious massive purple lamp not far from a beautiful historic church with their gerbil dozing nearby as the bells are ringing while their teacher cheers loudly and their stepmother counts the stars  by nightfall the kittens wake up and shortly afterwards breakfast is served
- on a pleasant evening ava is holding a charming new wallet in front of a sprawling terrace with her bunny waiting patiently as the bakery is giving out samples while her teacher skips along and her playmate waters the plants  by teatime everyone sits down to eat and shortly afterwards everyone cheers while the waves sparkle softly nearby
- craig is sharing a big weathered black notebook not far from a mysterious enormous historic seafront with his gerbil peeking out as the farmers are bringing in the hay while his nanny skips along and his grandpa gives a big hug  by evening he decides to bake a pie for the neighbors and finally the cows moo while the bells peal peacefully

Five 24-word samples:
- in the firelight irene is lifting a classic red toaster beside a dreamy large ancient temple with her gerbil peeking out as the lilacs are blooming while her grandma plays the accordion and her teammate laughs happily  after supper she is admiring a mini new pan not far from a pleasant marsh as the plums are ripe while her stepmother hangs up flags and her tutor cheers from the porch  at bedtime she is feeding a handsome gray bear alongside a charming toyshop as grandma is baking pies while her godmother bakes cookies  by evening she decides to go stargazing and afterwards the orchestra plays while the bells peal slowly by the shore
- on a quiet wednesday afternoon craig is carrying a pocket-sized red stroller next to massive highlands with his duckling peeking out as grandpa is turning ninety while his nanny laughs happily and his godfather brings lemonade  after a while everyone cheers and meanwhile the cows moo while the waves shimmer nearby
- on a balmy saturday evening vera is sketching a nice white tambourine alongside a plain massive newly built aquarium with her chick peeping happily as the bells are ringing while her playmate pops some popcorn and her grandpa hands out balloons  by nightfall she decides to go hiking in the hills after which the doorbell chimes so everyone sleeps peacefully
- at bedtime nora is holding a large wind chime beside a gorgeous compact modern pantry with her kitty dozing nearby as the lambs are born while her godfather gives a big hug and her grandpa sprinkles glitter  by nightfall the dancers twirl and hence the flowers bloom as the lanterns shimmer peacefully
- in the moonlight alex is showing an elegant enormous gray mailbox beside a broad promenade with his pup sniffing the flowers as the bakery is giving out samples while his schoolmate waves a scarf and his playmate bakes a pie  by teatime the dancers bow which is why everyone is laughing while the clouds roll by calmly nearby

Rhyming poem samples (two 12-word, one 24-word):
- william brings home a big waterfall / while his teacher smiles at a friendly snowball / at noon he looks at a red teddy bear / but his godfather likes a lovely armchair / at bedtime he sings of a cozy treehouse / till his schoolmate remembers a dreamy lighthouse / by noon he draws a golden daffodil / as his neighbor notices a jolly mill
- emily brings home a shiny pancake / while her auntie shows us a red cupcake / at bedtime she spots a jolly fig / so her classmate remembers a purple wig / at noon she admires a spotted pail / and her teammate waves at a golden ponytail / by noon she looks at a striped scarecrow / but her grandpa sings of a cozy rainbow
- walter likes a gentle ponytail / and soon his godfather shows us a big pail / at bedtime he dreams of a quiet purple firefly / and his grandmother finds a lovely striped bow tie / at last he hugs a jolly golden windmill / while his stepmother notices a shiny daffodil / by noon he sees a dreamy raincoat / as his schoolmate admires a cheerful moat / at noon he spots a spotted bell / meanwhile his teacher picks a red doorbell / on sunday he draws a cozy wig / so his teammate points at a white fig / at the fair he sings of a white lunchbox / but his grandpa thinks of a red toolbox / at noon he remembers a friendly dollhouse / till his grandma looks at a red treehouse

## v1.0.20 (2026-12-18)
- Paste and Copy buttons: when the browser blocks the clipboard inside the page, the app now says so and selects the box, so you can paste or copy by hand (Ctrl+V / Ctrl+C or long-press). Copy only shows Copied when it worked.
- The 12-word seed card now shows the words as one block of large text in a soft box, like the phrase box, instead of 12 small numbered tiles. It has its own Copy button beside Print or save, in the same style as Paste and Copy.
- Each address card's Print or save button now uses the same filled, rounded style as Paste and Copy, and the swipe hint under the cards is a little larger and in the card's ink colour.
- Fixed: long addresses (such as Ethereum's) ran past the card's edges and lost characters. The address text now breaks into even lines that fit the card.
- Generate and Allow BIP39 words now sit together inside one pastel blue card. The toggle is navy with white text when on, and soft white when off, like Paste and Copy in the phrase card.

## v1.0.19 (2026-12-18)
- Allow BIP39 words is now its own rounded toggle button under Generate, in the same style as Paste and Copy: light blue with a navy tick when on, dim grey when off.

## v1.0.18 (2026-12-18)
- Went back to the long names list, then removed every name that could confuse: names that are also everyday words (Grace, Lily, Ruby, Rose, Holly, Daisy, Jasmine, Ruth, Bella, Mark, Frank, Jack, Max, Victor), brands (Wendy, Chloe), names easy to spell another way or mix up (Sara, Zoe, Sophia, Sophie, Eva, Elena, Lena, Lara, Mila, Isabella, Gabriella, Abigail, Natalie, Rebecca, Megan, Kelly, Monica, Mateo, Marco, Zack, Jake, Chris, Steve, Lucas, Louis, Brian, Elliot, Nico, Kai, Milo, Theo, Samuel). Added Carol, Craig, Dave, Michael and Ted from the Alice and Bob list. Now 36 women's names and 48 men's names. No seed changes.

## v1.0.17 (2026-12-18)
- Names list replaced with the 30 names, based on the Alice and Bob cast: women Alice, Carol, Emma, Eve, Fiona, Grace, Hannah, Judy, Mallory, Nora, Olivia, Peggy, Trudy, Vera; men Bob, Charlie, Craig, Dave, Frank, Isaac, Michael, Oscar, Pat, Rupert, Sam, Trent, Ted, Victor, Walter, Will. Word lists only shape suggested sentences, so no seed changes. Each name now carries fewer bits, so suggested sentences may run a little longer.

## v1.0.16 (2026-12-18)
- Removed the name Zara from the names list. Word lists only shape suggested sentences, so no seed changes.

## v1.0.15 (2026-12-18)
- Copy is greyed out and can't be pressed while the phrase box is empty.

## v1.0.14 (2026-12-18)
- The Addresses title, the coin picker and the address cards now sit together on one pastel card, with the QR drawn on that same colour.
- The phrase box uses the same look as the seed words: a soft white box with dark ink on the card colour.
- The phrase box now grows to show the whole phrase, after Generate, Paste, typing and screen turns.

## v1.0.13 (2026-12-18)
- The phrase now sits in its own pastel card. Paste and Copy are small rounded buttons inside that card, under the text, instead of big squares beside it.
- The seed card's Print button now uses the card's matching ink.

## v1.0.12 (2026-12-18)
- Each address card is now one card: the QR picture is drawn on the card's own pastel colour, with no white box, and the extra address line under it is gone.
- Text on every card uses a dark ink of the same hue as the card (navy on sky blue, deep green on mint and so on), dark enough for the QR to scan.
- Removed the word "foal" from the sentence word lists (nouns and pets). Word lists only shape suggested sentences, so no seed changes.

## v1.0.11 (2026-12-18)
- The Allow BIP39 words checkbox is now a rounded square (squircle where supported) with a white fill and blue tick when on, matching the buttons.

## v1.0.10 (2026-12-18)
- Every card now gets its own bright pastel colour (mint, aqua, pink, peach, lavender, sky, butter, rose), different from the card before it, with dark text. Address cards pop in too.

## v1.0.9 (2026-12-18)
- The 12-word card is now bright green with white word boxes, clearly different from the blue button, and it pops in when it appears.

## v1.0.8 (2026-12-18)
- No more automatic scrolling after a new phrase or the BIP39 toggle, so the phrase stays on screen to read.
- The top card (button, BIP39 strip, phrase box) fills most of the screen; the 12-word card peeks in below it, so you know to scroll.

## v1.0.7 (2026-12-18)
- The app is now the folder's main page (index.html), so it opens directly with no flash of the old page.
- The old full generator page moved to generator.html. app.html now just forwards to index.html.

## v1.0.6 (2026-12-18)
- App name and version shown as a title at the top of the screen.
- Allow BIP39 words moved up: it is now a strip joined to the bottom of the Generate button, and the whole strip toggles it.
- The status line only appears when there is something to say (working, or an error).

## v1.0.5 (2026-12-18)
- Fixed: the 12 seed words were there but invisible. The app's seed card used the class name "sheet", and the generator's stylesheet makes sheets black text on white; with the app's dark word boxes the words were black on dark. The app's card classes now have their own names and set their text colour.
- Removed the change log link from the app screen (this file stays in the folder).

## v1.0.4 (2026-12-18)
- Fixed: the 12 seed words were blank. The app's own boxes had the same names (ids "out" and "copy") as parts of the hidden generator, so the generator wrote its wallet sheets over the app's seed card. The app's parts now have their own names.

## v1.0.3 (2026-12-18)
- Apple-style continuous corners (squircle) where the browser supports CSS corner-shape; plain rounded corners elsewhere.

## v1.0.2 (2026-12-18)
- Copy button to the right of the phrase box; Paste on the left.
- Paste, Copy and the phrase box are the same height; Paste and Copy are square.
- Rounded-square look throughout: smaller, even corner rounding on buttons, cards and boxes.

## v1.0.1 (2026-12-18)
- Version number shown in the page title and under the controls.
- Allow BIP39 words checkbox (on by default, at most one BIP39 word per 12 seed words).
- A status line shows "making your 12 words", or the error, so a missing seed is never silent.
- The 12 words show even if drawing the address cards fails.
- After a new phrase, the page scrolls to the 12 words.

## v1.0.0 (2026-12-18)
- Big Generate button, Paste, text box, 12-word card, coin picker, swipeable address cards with QR, Print or save.
## Restored v1.0.42
- Back to v1.0.42. The app is exactly v1.0.42 again and shows that version number. v1.0.43 to v1.0.47 are undone.


## Wallet prototype (wallet.html, merged into index.html in v1.0.250)

### w0.1.1 (2026-12-22)

The watch key (view-only key) now has its own way out and in, outside the Send flow.

- Export: a "Watch key" link under the address cards, with a QR-code line icon, shown whenever a phrase or BIP39 mnemonic is on the page. It opens the watch key as a QR code with a copy icon, in the mnemonic card's colors turned around. The pop-up says plainly that it shows your addresses and balances on another device and lets it make payments for this one to sign, that it can never spend, and that anyone who has it can see your balances.
- Import: while the phrase box is empty, a scan icon sits where the copy icon goes (there is nothing to copy then). It scans a watch key, a BIP39 mnemonic or a private key straight into the phrase box, which works out which it is. Pasting still works the same way.
- The note under a pasted watch key now reads: it sees your addresses and balances, makes payments for your offline device to sign, and can never spend.

### w0.1.0 (2026-12-22)

The first wallet prototype, on the same single page as the phrase and the address cards.

- Every coin card has two new icons. Receive (top right) shows the address as a big QR code with a copy icon, and a Check balance button. Send (top left, next to the eye) sends from that card's address.
- Send asks one question first: sign on this device, or on an offline device.
  - On this device: type the address (or scan it) and the amount, pick a speed, check the payment worked out from the payment itself, then Sign and send. A red warning says this is for small amounts, because a phrase kept in notes, screenshots or the clipboard of an online phone is what thieves look for.
  - On an offline device: this device shows a watch key as a QR code, with three short steps. The online device pastes or scans the watch key into the phrase box, taps Send on the same card and shows the payment QR code. This device scans it, shows what it pays, signs it and shows the signed payment, which the online device sends.
- The phrase box now also reads a watch key (CARDS:VIEW1:...). It shows the address cards of Bitcoin, Ethereum, Dogecoin, Litecoin and Dash, with no mnemonic and no eye, and its Send makes the payment for the offline device to sign. It can never spend by itself.
- The page goes online only when you tap Check balance, or when a payment needs the address's coins, the fee and the sending. Nothing else leaves the page, and no key ever does.
- Change from a payment comes back to the same card's address, so the card keeps showing what is left.
- Sending works for Bitcoin, Ethereum, Dogecoin, Litecoin and Dash (mainnet). Other coins can receive; their Send says it isn't built yet. A pasted private key can't send yet.
- Under the cards, "Why this is the safest wallet" opens a short explanation: most cold wallets plug into online devices; here any reset phone or laptop becomes the offline signer, payments move as QR codes, and the device can be reset again after signing.
- js/wallet.js (shared with cards.html) can now send change to the receive chain when a page asks; cards.html works as before.
- js/wallet-ui.js and css/wallet-ui.css are new.

## Two-device wallet (cards.html, removed in v1.0.250)

### v0.1.2 (2026-12-19)
- Online phone: when the balance lookups can't reach the internet, one plain note says so (in the preview: open the page on GitHub Pages to check balances) and each coin says "no network", in place of "couldn't check: Failed to fetch" five times. It no longer retries when there is no network, so the note shows at once. Each coin still shows its first address, to receive with.

### v0.1.1 (2026-12-19)
- The view-only key is always one QR code (before, it split into a looping series because it is about 670 characters).
- A copy icon beside the view-only key copies it as text.

### v0.1.0 (2026-12-19)
First version, from a blank file.
- The first screen asks which phone this is: Offline signer or Online phone. The page remembers the choice; "switch" at the top changes it.
- Offline signer: the generator, in the same look as index.html. Generate poem, the poem box, the BIP39 mnemonic with its word count, and a row of address cards for Bitcoin, Ethereum, Dogecoin, Litecoin and Dash. The poem and the 12 words come from the same generator code as index.html, so the same poem gives the same words and addresses.
- Show view-only key: one QR code with an account public key for each of the five coins. It shows every address and balance, and it can never spend.
- Sign a payment: scans the payment from the online phone, shows who gets what, the change back to you and the fee, worked out on this phone from the payment itself, and refuses a payment whose coins aren't from this seed. Then it shows the signed payment as a QR code.
- Online phone: scans the view-only key once and keeps it. For each coin it checks the addresses in order until five unused ones in a row, and shows the used ones and the next free one as cards with their balances.
- Send: address (typed or scanned), amount or All, and a speed. It makes the unsigned payment as a QR code (Bitcoin uses PSBT, the standard format), scans the signed one back, checks it is the same payment, and sends it to the network with a link to the block explorer.
- Long payments show as a looping series of QR codes; the scanner joins the parts.
- Balances and sending: mempool.space (Bitcoin), litecoinspace.org (Litecoin), BlockCypher (Dogecoin, Dash), publicnode.com (Ethereum). Only the online phone uses the internet.
- New outside libraries: @scure/btc-signer 1.3.2 and micro-packed 0.6.3, checked against npm and their GitHub tags (see external/SOURCES.md).
- Sample check: known test seed addresses match for all five coins; signing checked for Bitcoin, Dogecoin and Ethereum.
