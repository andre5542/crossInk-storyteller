## [Unreleased]

### Added

- Send reading time to a Storyteller server that has reading stats (andre5542/storyteller). With `Storyteller` as the sync server type, `Include Stats` in `Settings > System > Sync Server` can now be turned on. Each reading session the reader already records (from the moment you start turning pages until you stop for a while) is then sent at the next sync to Storyteller's reading stats, where it adds up with time from KOReader, the Storyteller app and the web on the Stats page. Each session is counted once, even when it is sent again. Sessions of books that did not come from Storyteller, or that Storyteller cannot match, are not sent. A Storyteller server without reading stats reports the stats part of a sync as `Not supported` and keeps the sessions on the reader.
- Sync clippings with a Storyteller server that has annotation sync (andre5542/storyteller). With `Storyteller` as the sync server type, `Sync Clippings` in `Settings > System > Sync Server` and every sync that already covers clippings send this reader's clippings to Storyteller as highlights, and bring highlights made in KOReader, the Storyteller app or the web reader into the book's clippings list, placed in the right chapter. Deleting a clipping deletes it everywhere, and a highlight deleted elsewhere leaves the reader at the next sync. With `Auto Sync` on close, closing the book or letting the reader sleep sends a clipping you just made or deleted, even if you did not turn the page. Bookmarks sync the same way: a bookmark made on the reader shows in KOReader, the Storyteller app and the web reader at the start of its page, a bookmark made there appears in the reader's bookmark list in its chapter, and deleting one deletes it everywhere. Notes without highlighted text stay on the other devices, and a clipping's note and colour are not sent. Moving or renaming a book on the card starts its bookmark sync over, which can send its bookmarks a second time. Highlights from other devices are listed without being marked on the page, since the reader's page layout is its own. An upstream Storyteller server, without annotation sync, keeps clippings local as before.
- A Storyteller book's description page (`File Transfer > Storyteller`, then a book) shows a few facts beside its cover: your reading status and how far you are (`Reading · 43%`), the download size and page count (`2.0 MB · 485 pages`), the series and number, the collections it is in, the publication year and language, and its tags. They fill the space beside the cover first; the rest goes under it, two lines at most, so the summary keeps the page. They come from the book's record on the server, one request per book opened, after its cover. The X3 and X4 builds show them; a server that refuses the request leaves the page as before for the rest of the visit.
- `Clipping Hold Moves By` in `Settings > Controls` sets how far holding a direction button moves while you select a clipping with the buttons: `Word`, `Line` (the default), `Paragraph` or `Page`. Holding Right or Down moves forward and holding Left or Up moves back, one step at a time, both before you mark the start and while you choose the end. On the X3 the front Left and Right buttons hold the same way, so a held button no longer crawls word by word. With `Paragraph` or `Page`, before you mark the start a hold jumps to the first word of the next paragraph or page; once the start is marked, it ends the selection on the last word of the paragraph or page. A single press still moves one word (Left and Right) or one line (Up and Down). The selection still covers the current page and the two after it.
- `Full-Page Image`, a new shortcut action for any button shortcut (side buttons, power button, long-press Back or Select, Power + Up and Quick Actions). In an EPUB, it shows the page's largest picture as big as the screen allows, keeping its shape, so a small map or diagram can be read. Press any button (or tap the screen) to go back to the page, so the same button toggles between the two. On a page with no picture it says `No image on this page`. The bigger copy keeps its own cache file, so the page's own picture is not redrawn. It follows the reader's `Images` setting: `Display` shows it in gray, `Display (B&W)` in black and white.
- `Reading status` in the Storyteller menu (`File Transfer > Storyteller`) lists your books by Storyteller's reading statuses, `To read`, `Reading` and `Read`, like `Collections` does.
- Downloading a single book from an OPDS or Storyteller list shows how much has arrived under the progress bar (`4.4 of 16.5 MB`), as `Download all` does.
- `Battery Current` in `Settings > System > Advanced` shows what the battery chip measures on readers with a fuel gauge (the X3): the current being drawn right now, the average, the voltage, the charge left in mAh and the chip's own estimate of the time left. It refreshes every 5 seconds without resetting auto-sleep, so you can watch how much a setting, a page turn or Wi-Fi costs. Unplug USB first, since charging reverses the reading. Drains under about 5 mA can show as 0. Readers without a fuel gauge do not show the entry.
- `Retry` on the `Update failed` screen of `Check for Updates`. Before, the only way out was Back, which restarted the reader. Retry runs the step that failed again: the update check if the release list could not be read, or the download if the firmware download or its sha256 check failed. If Wi-Fi dropped, it opens the Wi-Fi list first. A firmware built for another device still offers only Back.
- `Prev Book` and `Next Book` on a Storyteller book's description page (the Left and Right buttons, or the buttons on touch readers) move to the neighbouring book in the list without going back to it. The side buttons scroll a long description.
- Hold Select for a second on a downloaded Storyteller book to delete it from the reader. It asks `Delete this book from the reader?` first, and the row and `Download all` count update straight away. While `Download all` runs, it asks you to stop the downloads first.
- Long OPDS lists (a Storyteller library of thousands of books in `All books`, for example) are easier to get through. The header shows which part of the list a page holds, such as `Storyteller  51-100 of 10000`. Pressing Down past the last book loads the next page and Up past the first loads the previous one, instead of jumping back to the top of the same page, which made a large library look like it ended after 50 books. A `Go to page (1 of 200)` row lets you type a page number and jump straight to it. It works on Storyteller's own pages and on any catalog that sends a whole long list at once.
- Hold Select for a second on a Storyteller list's `Download all` row to delete that list's downloaded books. It counts them first and asks `Delete 12 downloaded books?`; only books from that list that are on the reader are deleted, never other books. When every book of a one-page list is already downloaded, the list also shows a `Delete downloaded (N)` row.
- While `Download all` runs, the Storyteller menu's download row shows the book in flight, its size and the speed (for example `Book Title · 1.2 of 3.4 MB · 52 KB/s`), and the header shows the queue position and size (`2/12 · 1.2 of 3.4 MB`), so a large book or a slow connection is easy to tell apart. Each saved book is also logged with its size, time and KB/s.
- `Update Channel` in `Settings > System > Advanced` (next to `Online Updates`): `Stable` or `Nightly (untested)`. Stable offers only the release marked Latest, as before. Nightly offers the newest release including untested pre-releases, which is what each build of `main` is published as until it is promoted. Stable is the default, so nothing changes until you switch. See `docs/release-channels.md`.
- `Auto Sync` in `Settings > System > Sync Server` syncs a book automatically: `Book Open`, `Book Close`, `Open and Close`, or `Off`. Opening syncs the book once its first chapter is laid out; leaving it for Home sends your position if you turned a page since. It only uses a Wi-Fi network the reader already knows: no network list, and it gives up quietly when that network is out of range. Closing a book never moves your position and never asks: it always sends yours. Off by default; setups that had the earlier on/off switch on keep `Open and Close`.
- `Also on Power On/Off` in `Settings > System > Sync Server` extends Auto Sync to the power button and sleep timeout: powering on into a book counts as opening it, and powering off as closing it. With `Book Close` and this on, pressing power joins the saved Wi-Fi network, sends your position and sleeps, with no prompts or button presses, so you can pocket the reader right away. Skipped when the page has not changed since the last sync; Quick Lock still sleeps at once. Off by default.
- The reader menu's `Sync Book` is split into `Fetch Progress` and `Push Progress`, as in KOReader. Fetch takes the server's position when it is further and asks when it is behind; it never sends this reader's position unless you choose `Keep local and sync`. Push sends this reader's position without asking. Shortcuts set to Sync Book (power button, long-press menu) still compare and choose as before.
- Sync reading progress with a Storyteller server. Choose `Storyteller` as the sync server type, enter the server address and your Storyteller username and password, then use Sync Book as usual. Books downloaded from Storyteller's OPDS catalog are recognized automatically; other copies are matched by title. Positions are exchanged as KOReader XPointers, so Storyteller can carry them to its read-aloud and audiobook players. Reading stats stay local.
- Browse your Storyteller library from `File Transfer > Storyteller` once Storyteller sync is set up, with no separate OPDS server to configure. The menu offers Search, Currently Reading, Recently Added, All books, Collections, Series and Authors. Books already on the card show `Downloaded` and open when selected, and a finished download offers to open the book right away. `Download all` queues every book in the list, across all its pages, that is not on the card yet, taking the plain ebook when Storyteller also has a read-aloud copy. The queue downloads in the background while you keep browsing, with progress in the header and on the menu. Leaving the screen pauses it; `Resume downloads` continues where it stopped, and books that failed are offered again. Picking a book while the queue runs adds it to the queue. A book Storyteller has as both a read-aloud copy and a plain ebook shows as one row that downloads the plain ebook; read-aloud-only books are listed as before. Large libraries stay quick: whether a book is already on the card comes from the download record rather than a search of the download folder, and covers are spread over subfolders.
- Link a Storyteller account by code instead of typing a password: with `Storyteller` as the sync server type, choose `Settings > System > Sync Server > Link with code`. The reader shows the address to open, a short code, and a QR code that opens the approval page with the code filled in. Once you approve it while signed in to Storyteller, sync and the Storyteller library use the linked account. Linking needs a Storyteller version with device sign-in (2.12.0 beta 3 or later); older servers show that the server cannot link by code. The link lasts as long as a Storyteller web sign-in (30 days); the reader asks you to link again when it expires. Entering a different username or password replaces the link.
- `Add Server` in the OPDS server list offers the catalogs KOReader ships with: Project Gutenberg, Standard Ebooks, ManyBooks, Internet Archive, Fireside Folio, textos.info (Spanish) and Gallica (French). Picking one adds it in one step; `Custom server` opens the editor as before. Catalogs already in the list are not offered again. Standard Ebooks serves its catalog to reading apps on its allowlist (KOReader is on it, CrossInk is not yet) and to Patrons Circle members: until CrossInk is added, edit the server and enter your Patrons Circle email as the username, leaving the password empty, or the catalog says it needs a login.
- Books from the Storyteller library are saved in `/Storyteller/<letter>/` (for example `/Storyteller/A/Ada Reed - Title.epub`), so no folder on the card holds the whole library. The letter is the file name's first, which is the author's by default; accented letters go under their base letter, digits under `0-9`, and anything else under `#`. A download folder set in the OPDS settings replaces `/Storyteller`, still split by letter. Books downloaded earlier to the top folder, or copied there by hand, are still found and open without downloading again, whether you pick them or use Download all.
- Storyteller book lists show each book's cover. Covers are fetched once at row size and kept on the card. Storyteller normally sends covers as WebP, so the X4 Classic build includes a small WebP decoder (libwebp, decode only). The X3 and X4 builds show JPEG and PNG covers and ask the server for them; a Storyteller server with andre5542/storyteller `fix/opds-jpeg-covers` sends JPEG. When a server only sends WebP to an X3 or X4, or refuses to sign in for covers, the list switches to text after the first try for the rest of that visit, without blank cover spaces. Books without a cover keep an empty space, and covers also stop after three failed downloads in a row.
- For developers: the simulator now runs with the X3/X4's memory by default. The firmware gets the C3's heap (about 236 KB, with what ESP-IDF itself uses taken out), Wi-Fi and TLS connections take the memory they take on the reader, task stacks come out of that heap, and network and SD transfers run at device speed, so a flow that runs out of memory on the reader fails in the simulator too. `CROSSPOINT_SIM_DEVICE_LIMITS=0` turns it off. A 32-bit build (`pio run -e simulator-c3`) has the C3's exact data sizes. See `docs/simulator-device-limits.md`.
- For developers: a regression suite that every pull request and every release must pass (`tools/regression/`, `.github/workflows/regression.yml`). It runs the firmware in the simulator under the X3/X4 memory and network model and drives 11 flows with button presses, waiting for what the screen shows: first boot, Settings, Library, sleep and wake, the Storyteller library, 300- and 10,000-book lists, Download all while browsing other lists, Delete downloaded, a language download, and Check for Updates on both channels. A run fails on a hang, a Loading screen that stays up, a crash or device-level out-of-memory, memory below a flow's floor, a dialog that shows the same button twice, or a screenshot that differs from its saved reference. The firmware release workflow publishes nothing unless the suite passes. Each run keeps a report with screenshots and diffs, every flow's full serial log, and a symbolized backtrace on a crash. The simulator library is now pinned to one commit instead of following its latest version.
- For developers: a USB test rig for a real X3/X4 (`tools/device-rig`). The `device-rig` build accepts button presses over USB serial (`CMD:KEY:DOWN`), and `rig.py` flashes it, presses buttons, takes exact screenshots, checks memory floors and, with a webcam, photographs and reads the panel. `calibrate_heap.py` fits the simulator's memory figures to a real reader's log. Normal and OTA builds do not include the serial button command.

### Changed

- In the library's grid view on the X3 and X4, the front Left and Right buttons now move from book to book, like on other screens, and holding one jumps a page. The side buttons open `Sort` (top) and the menu (bottom), with their labels beside the grid. The list view keeps its buttons.
- This fork's GitHub repository is now `andre5542/crossInk-storyteller`. `Check for Updates`, `Update Channel`, the release notes link and the reader's User-Agent use the new name. Readers on older builds keep finding updates, because GitHub forwards the old name to the new one.
- Automatic Wi-Fi connections (auto-sync, Sync Books and the other screens that join a saved network) are quicker after the first one. The reader remembers which access point and channel worked last and joins it directly, instead of scanning every channel first, so the radio is on for less time per sync. If that access point is gone or has changed channel, it scans as before. The memory survives sleep and the silent restart that auto-sync uses, but not a power loss, so the first connection after the battery runs flat scans as before.
- Selecting a book in a Storyteller list opens its description page first, where `Download`, `Read` (when it is on the reader) or `Cancel` (when it is waiting in the download queue) does the rest. Before, Select downloaded or opened the book straight away, so a stray press could start a download. The list's hint says `Open` on book rows.
- In a long OPDS or Storyteller list, Up at the top of page 2 or later turns back to the previous page. Before, it opened Search, so the previous-page row could not be reached with Up. Backing out of Search keeps your place in the list instead of jumping to its last row.
- `Retry` after a book download that failed partway carries on from the part already on the SD card instead of downloading the whole book again, so a 16 MB book that stopped at 10 MB only fetches the last 6 MB. Picking the same book again after going Back does the same. It asks the server for the rest of the same version of the file (If-Range), so a book that changed in the meantime starts over. Cancelling a download still throws its part away, and leaving the library deletes a saved part nobody came back for.
- Up at the top of a list's first page no longer opens Search; it moves to the list's last row like any other list. Search is now something you select and confirm: `Search` in the Storyteller menu, or a `Search` row at the top of the first page of a plain OPDS catalog list that offers search. On touch readers the search icon in the header still works.
- Storyteller lists show 25 books a page instead of 50. Storyteller's own pages (50 books by default) are split in two on the reader, so each page needs about half the memory, a page loads sooner, and the header, `Go to page (N of M)` and Up/Down paging count in pages of 25. Long lists stayed at about 96 KB free on an X3 in the simulator before; they now stay at about 113 KB over 30 page loads of a 700-book library.
- `Download all` and `Delete downloaded` act on the page shown, not the whole list. The row shows how many of the page's books it will download (`Download all (25)`); move to the next page and use it again for the rest. They no longer reload every page of the list, which on an X3 could end in `Failed to fetch feed` on 23- and 40-book collections. When a page's books have all downloaded, its row turns into `Delete downloaded (N)`.
- The OPDS server list no longer comes with built-in catalogs. None of KOReader's catalogs worked reliably on the X3/X4, so a fresh card starts with an empty list, and a card from an earlier build drops the catalogs it was given (Project Gutenberg, Standard Ebooks, ManyBooks, Internet Archive, Fireside Folio, textos.info, Gallica) unless you signed in to one. `Add Server` still offers each of them in one step.
- Each build of `main` is now published as a Nightly pre-release (`Nightly <version>`) instead of the Latest release. A reader on the Stable channel is offered a build only after it is promoted with the `Promote release` workflow. Readers on Nightly get every build.
- Sync conflicts offer `Use server`, `Keep local and sync` and `Keep local`, instead of `Apply Remote` and `Upload Local`. `Keep local` keeps this reader's position without sending it.
- `Sync Behavior` is replaced by two settings, `Server is ahead` and `Server is behind`, each `Silently`, `Prompt` or `Never`, as in KOReader. New setups prompt when the server is ahead and keep (and send) this reader's position when the server is behind. Existing setups keep their behavior: Smart sync becomes Silently and Never, Ask on conflicts becomes Prompt both ways. Older firmware reading the same settings file still finds a `Sync Behavior` value.
- Online firmware updates come from this fork's releases (github.com/andre5542/crossInk-storyteller) instead of official CrossInk, so `Check for Updates` installs the newest Storyteller build for the X3/X4 and X4 Classic. Each build of `main` is published as a release numbered `<version>.<build>` (for example `2.0.0.57`), which is newer than any build installed before. On by default (see below); `Settings > System > Advanced > Online Updates` turns it off.
- Online Updates is on by default, so `Check for Updates` shows in `Settings > System` right away. The reader never updates by itself: it only checks when you open `Check for Updates`, and installs only after you confirm. Turn `Settings > System > Advanced > Online Updates` off to hide the entry again; readers that already saved it as off keep it off, while settings files without the option (older versions) now start with it on.
- The OPDS server list holds up to 12 servers.
- OPDS catalogs are requested the way KOReader requests them: with KOReader's `Accept` header (OPDS 2 JSON or OPDS 1 Atom), an uncompressed body, and cookies kept for the visit, so a cookie a catalog or the service in front of it sets on one page or redirect is sent back on the next page and on book downloads. Leaving the catalog forgets them. The reader now identifies itself as `CrossInk/<version> (ESP32; https://github.com/andre5542/crossInk-storyteller)` to every server, instead of `CrossInk-ESP32-<version>`, so servers that list clients (Storyteller among them) show it as CrossInk.
- An OPDS catalog that answers 403 shows `The catalog refused this reader` instead of `Failed to fetch feed`, and one that wants a login when none is set shows `This catalog needs a login` instead of `Check username and password`.
- With `Storyteller` as the sync server type and no address entered, the reader uses `http://storyteller.local:8001`, and the address editor starts with it filled in.
- The sleep screen defaults to the book cover. Without an open book, or when the book has no cover, it shows the dark screen as before. Settings you already saved are kept.
- Cards with many books in the top folder start up and open File Transfer faster. Looking for the boot-screen, sleep, font and dictionary folders (in any letter case) used to read the whole top folder once per folder name that was missing: twice at every start, and twice more each time the font list was checked. Each check now reads it at most once.

- Automatic syncs (Auto Sync on open or close, and `Also on Power On/Off`) leave the page on the screen with a small `Syncing progress...` note, instead of clearing it for the sync screen and Wi-Fi screen. The page stays until the reader repaints it, or Home or the sleep screen replaces it. When a sync on opening worked, the page comes back with a `Progress synced` note that the next page turn clears. The full sync screen still appears when the sync needs an answer (the server is ahead and set to `Prompt`) or fails. Syncs you start from the menu show the sync screen as before. The X3 and X4 do not have the memory to keep a book open while Wi-Fi runs, so the reader still restarts into a network mode for the sync; this only changes what the screen shows.
- Auto Sync on opening or closing a book now waits 2 seconds with a `Syncing in 2 s. Back to skip` note before it starts. Press Back (or tap, on touch readers) in that time to skip the sync: closing goes straight Home, opening keeps you on the page. Other buttons wait until the sync starts. Syncs on power off are not delayed.

### Fixed

- Syncing reading stats with Storyteller no longer reports `Sessions: Invalid sync data (HTTP 200)` when every session that could go was sent. Sessions the reader keeps for later, such as one that ends after the current time because the clock was corrected during sync, or one for a book Storyteller hasn't matched yet, now stay on the reader for a later sync instead of failing the whole sync. `/.crossink/sync.log` now notes how many sessions were sent, kept or set aside and why a sync stopped, so a failure can be traced. Sessions now go to Storyteller eight to a request instead of one at a time, and each book is looked up once per sync, so a reader with a long backlog of reading sessions no longer sits on `Loading...` for minutes during Sync Book.
- Browsing Project Gutenberg (and any OPDS catalog whose pages link a search description) no longer makes an extra secure connection for every page. Gutenberg links a search description from each page that its server answers with 404, so every page and every book opened cost a second TLS connection, at the point where an X3 has the least memory free (about 51 KB in the simulator). The reader now asks once per visit and remembers the answer, whether it gave a search or not; a request that was cancelled or dropped is tried again on the next page.
- The book facts on a Storyteller description page (status, size, collections and the rest) now show for an account signed in with a username and password. Storyteller refuses a password on the request that reads a book's details, so the page stayed as before. The reader now signs in once for a token, as reading sync does, before it loads the cover. If that sign-in or the request fails, a line in `/.crosspoint/download_log.txt` says why.
- `Clipping Hold Moves By` set to `Paragraph` now finds a paragraph that starts at the top of a page. In books that separate paragraphs with space instead of an indent, a page break hid that space, so holding the button skipped the paragraph and the clipping text ran it into the one before. The reader now spots the end of a paragraph from its short last line. A page holding only a picture no longer counts as one of the three pages a clipping can cover, so the selection reaches the text after a full-page picture. When the next paragraph is past what the selection covers, holding the button keeps moving a line at a time to the last line instead of stopping.
- Storyteller covers now show on a book's description page on the X3 and X4. The cover converter refused to start unless 52 KB of memory was free, a limit meant for full-screen book covers, and with Wi-Fi on the reader has about 51 KB free there, so every cover was turned away (`cover could not be converted` in `/.crosspoint/download_log.txt`). A cover this small needs about 22 KB, so Storyteller covers now use a 32 KB limit. Book covers in the library keep the old limit.
- For developers: the mock Storyteller server used by the simulator tests now sends covers the way a real Storyteller server does, as a redirect from the book's cover address to an image address that needs the login, so the cover tests cover the redirect too. The Controls settings menu no longer logs an error about its row count since `Clipping Hold Moves By` was added.
- A Storyteller book's description page on the X3 and X4 no longer shows its actions twice: the row of `Prev Book`, `Download` and `Next Book` labels above the button hints is gone, since the hints already show the same actions. Touch readers keep their on-screen buttons. When a book's cover cannot be shown there, the reason (the server's answer, or a cover that could not be converted) and the free memory are now written to `/.crosspoint/download_log.txt`, and on a reader low on memory the catalog's open connection is closed first to make room for the cover.
- Storyteller lists on the X3 and X4 no longer draw book covers, and no longer open with an empty column on the left that went away a second later. Covers in lists never showed on the X3 and cost about 10 KB of memory while browsing. Instead, a book's cover now shows on its description page, beside the title and author, once the buttons rest for a second. It uses one small buffer of about 2.7 KB that is freed when you leave the page. If a cover cannot be fetched, the reason and the free memory are noted in `/.crosspoint/download_log.txt`. The X4 Classic keeps covers in lists.
- Large book downloads no longer stop with `The SD card stopped saving the book` when the SD card fails a write now and then. The reader gave up after three failed writes in the whole book, wherever they happened; it now carries on as long as the card saves more between failures, and only stops when the card fails three times in a row at the same point. It also waits longer before each try (half a second, then 1.5 and 3 seconds) and saves its progress to the card every 256 KB instead of every 32 KB, about 66 times for a 16 MB book instead of about 530, which is far less work for the card. This applies to single downloads and to `Download all`. A failed or retried download is noted in `/.crosspoint/download_log.txt` on the card, with how far it got, how many writes failed, the card's error code and, for a single download, the battery level.

- A book download the SD card could not save now says what went wrong instead of a bare `Download failed`. When the card stops taking the book partway through (after three tries to carry on from the last saved byte), it says how far it got, such as `The SD card stopped saving the book at 10.2 of 16.0 MB.`, so a card that always stops at the same point can be told from one that fails at random. A file it cannot create, finish or move into its folder says that too, and a download the server refuses the username and password for says `Check username and password`.
- After `Download all`, a book whose download failed shows `Failed` in the list instead of `Queued`, both while the other books are still downloading and after the run ends (failed books stay queued for `Resume downloads`, but nothing is downloading them). Resume shows them as `Queued` again while it retries. The in-progress percentage also stays on the right row when the list adds its `Download all` row during a run.
- A failed book download says why instead of only `Download failed`: the server can't be reached, the server no longer has the book's file (404), the server had an error (HTTP 5xx, with the code), the server refused the download (other HTTP codes), the connection dropped partway through, or the file arrived empty or damaged. A full SD card and an expired Storyteller link keep their own messages.
- With Sync on Sleep, the `Progress synced` note no longer stays on screen under the `Sleeping...` note. The sync puts the page back in the framebuffer after showing its note, so the next screen replaces it instead of being drawn on top.
- Moving between Storyteller pages no longer keeps the previous pages' longest titles, links and ids allocated: clearing a page now frees each row's strings instead of keeping their buffers.
- `Failed to fetch feed` now ends with the request's result code, the HTTP status and the free memory, for example `(1/0, 41/62 KB)`, so a failure on the reader can be diagnosed without a serial log.
- The Storyteller list no longer sits on `Loading` for minutes and then drops back. Back now works while a page loads (it stops the request; during `Download all` it keeps what was already queued), the `Loading` text gains a dot about once a second so a slow server does not look frozen, and a page that gets no answer gives up after 20 seconds with `Can't reach server` instead of 60 seconds per step. Before, the whole request blocked the reader: the screen did not redraw, Back was not read, and presses queued up until the request ended.
- Holding Select on `Download all` to delete a list's books now finds the books Storyteller sync matched in other folders (for example `/Books/Title.epub`), which the list showed as `Downloaded` but delete looked for only in the download folder, so it always said `No book in this list is on the reader`. The confirmation says how many books it will delete, singular for one (`Delete 1 downloaded book?`, `Deleted 1 book.`), and Back during the search stops it.
- A long Storyteller list's header and `Go to page` count now follow the server's own page size (`opensearch:itemsPerPage`). Pages with books the reader leaves out (audiobook-only books, for example) made page 2 of 994 books read `50-98` and the list `2 of 21` pages; it now reads `51-100` and `2 of 20`.
- Notices with nothing to choose (`No book in this list is on the reader`, `Stop the downloads first, then delete`, `Deleted 2 books`, skipped read-aloud-only books) show one `OK` button instead of two.
- A Storyteller download that crawls (under 8 KB in 20 seconds) closes its connection and continues from where it was on a fresh one, up to three times per book, instead of trickling for minutes. Each saved, failed or reconnected book is written to `/.crosspoint/download_log.txt` on the card (size, time, KB/s, Wi-Fi signal and free memory), so a slow download on the reader can be looked at afterwards.
- Deleting a Storyteller book from Library or Browse Files now clears its `Downloaded` badge in the Storyteller lists, so `Download all` fetches it again.
- Opening a list in the Storyteller library while books download no longer waits for the book in flight on the X3/X4. When the reader has no memory for a second connection, the book now pauses: it closes its connection, keeps what is already on the card, and continues from there (a Range request) once the page has loaded. Before, the page stayed on `Loading` with no button answering until the book finished, which looked like a crash with large books or a slow connection.
- `Download all` no longer counts the card's free space before every book. On a large card that check reads the whole FAT over SPI, several seconds per book; it now runs before the first book of a run and then every eighth book (and after a failed one).
- `Download Languages`: an SD error during a download (seen once for French on an X3, then the same language installed fine) is retried once automatically, starting the transfer over. If it fails again, the message names the step, for example `Download failed SD error: licenses/write`, instead of memory figures, and no longer repeats `Download`.
- Opening Settings on the X3/X4 no longer briefly needs a 34 KB block of memory. The settings list reserved room for one setting fewer than it has since `Update Channel` was added, so it doubled its storage on the last one; with Wi-Fi-heavy flows before it, that could fail and restart the reader. Found by the simulator's new X3 memory limits.

- The reader no longer falls asleep while Storyteller books download in the background under a popup (such as `Open the book now?` or the Download all notice). Auto-sleep stopped the downloads and woke to Home.
- Opening a list in the Storyteller library while books download no longer sits on `Loading` until the book in flight is done (over a minute for a large book on the X3/X4). The download pauses between network buffers, keeping its connection, while the page loads, then carries on. If memory is too low for a second connection, the page still waits for the book as before.
- The reader never downloads Storyteller read-aloud copies again: they hold the whole narration, often hundreds of MB. A book with only a read-aloud or audio copy is left out of `Download all` and its count, and `Download all` says how many books it skipped and why; picking one says there is no plain ebook to download. This undoes the change in the previous nightly that downloaded such books.
- Storyteller collections, series and authors show their book count again when the server sends one. Storyteller's count includes audiobook-only books, so it can be higher than the books listed inside.
- `Download all` no longer goes missing on the middle pages of a long list, where the previous-page and next-page rows used to take its place.
- The `Nightly` update channel offers the newest build again. It read only the first release in GitHub's list, and GitHub lists a promoted (Latest) release ahead of newer nightlies, so after v2.0.0.23 was promoted a reader on Nightly was never offered v2.0.0.24 or later. It now reads the first page of releases and picks the highest version that has firmware for the reader. A reader still on an affected version needs one update another way: `Settings > System > SD Card Firmware Update` with the release's `firmware-x3-x4.bin`, or `Stable` once the fix is promoted.
- A book's description in an OPDS or Storyteller catalog no longer shows raw HTML such as `<p>` or `&amp;`: tags are removed (a line break or paragraph becomes a space) and the common entities are decoded, even when the server labels the text as plain.
- `Download all` stays on a Storyteller list when only one book is left to download, and when books in the list are already queued. It used to disappear as soon as a single book was queued, leaving you unable to queue the rest.
- Storyteller downloads show that they are moving: the book being downloaded shows its percentage (or `Connecting`) instead of `Queued`, and the header and menu read `Downloading 2 of 12 (45%)`. Before, a queue that never started looked the same as one that was working.
- `Download all` and `Resume downloads` no longer leave every book on `Queued` with nothing happening when the reader is short of memory (the background download needs one free 10 KB block, which covers and the catalog connection can use up on the X3/X4). The reader now frees covers and the catalog connection and tries again; if it still cannot start, it says `Downloads could not start` and offers Retry, and the books stay queued. Covers in the list no longer take the network ahead of a waiting download.
- The `Syncing in 2 s. Back to skip` note is wiped from the page before the `Syncing progress...` popup goes up, so the two no longer sit over the page together.
- An automatic sync now ends with a `Progress synced` popup for about a second before the reader (or Home) comes back, instead of an easy-to-miss note on the page afterwards. A failed sync still shows its own screen.
- `Download Languages` tries the language list up to three times when the first request fails right after Wi-Fi connects, instead of showing `Download failed` at once. The first try uses the same wolfSSL connection as the other downloads, which needs far less memory than the ESP HTTP client's TLS; the second try uses the ESP HTTP client. A failure now shows the reason on screen.

- Opening a very large OPDS list, such as a Storyteller collection of 700 books from a server that sends the whole list at once, no longer leaves the reader loading for minutes. The reader stops downloading the list once a page (50 books) is full, instead of downloading and reading the rest only to drop it, and shows `Next Page` to go through the rest 50 at a time. `Download all` walks every book of such a list too, rather than only the first 50.
- `Settings > System > Device > Download Languages` no longer says `Downloads unavailable`. Language packs must match the English text the firmware was built with, and this fork adds its own text, so official CrossInk's download host has no packs for it. This fork now publishes its own language and hyphenation packs, built from its own text, to the `language-assets` branch of github.com/andre5542/crossInk-storyteller, and its firmware builds download from there.
- Closing a popup in `Download Languages` (Cancel, OK or Back, for example after a failed download) returns to the `Download Languages` list instead of Home.
- `Download all` in the Storyteller library no longer leaves the X3/X4 stuck on the loading screen (Power not answering) when it queues many books. The list on screen used to be reloaded after the downloads had started, and the reload waited for the network, which the download queue held from one book to the next until the last one. The list now reloads before the downloads start, and the queue lets a waiting page load go first between books.
- Pressing Back out of the Storyteller library while downloads are running asks first (`Keep` or `Stop and leave`). It used to stop them without a word.

- Large Storyteller books (such as a 16 MB EPUB with images) download reliably on the X3 and X4. The download used to sync the SD card after every 1 KB network buffer, tens of thousands of small card writes for one book, which made downloads slow, kept the screen waiting for the shared SPI bus, and ended in write failures after a few MB. It now syncs every 64 KB, and if a card write still fails, the download continues from the last saved byte instead of starting over. The background download also gives the screen time to answer buttons.
- The reader only downloads Storyteller's plain ebook. A link that names no format (which Storyteller answers with the read-aloud copy) asks for the ebook, and a book that only has a read-aloud or audio copy says there is no plain ebook instead of downloading it.
- `Stop downloads` clears the Storyteller download queue, and the queue is cleared each time the Storyteller library opens, so books from an earlier visit are no longer retried or shown as queued.
- ManyBooks, Gallica and Standard Ebooks, which an earlier build removed from cards it had set up, are added back once, along with any other of KOReader's catalogs the list is missing. Only cards that still hold one of the default catalogs get them; a list with only your own servers is left alone, and a catalog you remove afterwards stays removed. Project Gutenberg's `m.gutenberg.org` address still moves to `www.gutenberg.org`, and ManyBooks moves to `https`.
- Storyteller downloads in the background no longer share the network with cover and catalog requests. While a book downloads, a catalog page waits for it and covers wait their turn, so the reader never holds two connections and their buffers at once on an X3 or X4. A short cover request could also switch Wi-Fi power saving back on in the middle of a book download, which slows a transfer to a crawl; power saving now stays off until the last transfer ends.
- Selecting a book that is waiting in the Storyteller download queue, or being saved, offers `Cancel download`. A waiting book is taken out of the queue; the book in flight stops and the queue moves on to the next one.
- Selecting a Storyteller book that is already on the card opens it in the reader, also from its description screen (whose button now reads `Open`). A copy saved under another file name is found through the download record, and a file that is already on the card but was not recorded opens instead of being downloaded over itself.
- A book downloaded on its own from the Storyteller library or an OPDS catalog shows in the Library's history right away, before it is opened. Books saved by `Download all` are not added, so a whole shelf does not bury the books you are reading.
- Signing in, creating an account or linking with a code from `Settings > System > Sync Server` returns to the Sync Server screen instead of Home.
- Applying a synced position from another edition of a book, or from Storyteller's read-aloud copy, no longer lands on the wrong page when that position is in a chapter this copy does not have. The reader now goes by the synced percentage instead of reusing the other edition's paragraph number.
- Sync Books on an open Wi-Fi network, or one whose password you chose not to save, no longer stops at the network list for every book. The reader rejoins the network you picked until it restarts, and asks again if that network fails or you forget it.
- `Download all` in the Storyteller library no longer stops silently after 200 pages: it follows the catalog to its last page. If a page fails to load, the reader says how many books were queued and offers `Retry`, which adds the rest and skips the ones already queued.
- Two different Storyteller books with the same title and author (and so the same file name) are both kept. The second is saved with the start of its Storyteller id added, such as `Ada Marsh - Harbor Lights [548968b1].epub`, instead of replacing the first or being skipped as if it were already queued, and each opens its own file.
- `Download all` checks the top folder (or the download folder set in the OPDS settings) once per run, so a book copied there by hand is recorded as downloaded instead of saved a second time under `/Storyteller/<letter>/`.
- When a linked Storyteller account's 30-day link expires, the reader now says so and points to `Settings > System > Sync Server > Link with code`, instead of asking to check a username and password it never used. This shows in the Storyteller library, Authenticate and sync. Background downloads pause at the first refusal and keep the rest queued, rather than marking every book failed; `Resume downloads` continues once the reader is linked again.
- One cover that fails with a server error no longer turns covers off for the rest of a Storyteller list visit. Only that book shows without a cover; covers still stop after three failures in a row, or when the server refuses to sign in for them.
- Link with code no longer says the code expired when Storyteller approved it but the reply was lost on the way (a dropped connection or a proxy error). A code works only once, so the reader asks for a new code right away and says the approval didn't reach it; approving the new code finishes linking. If that reply is lost too, the reader says so instead of calling the code expired.
- A book removed from Storyteller and imported again (which gives it a new id) syncs again. When Storyteller no longer knows the book the reader had recorded, the reader looks the title up once more, records the new copy and syncs with it, instead of reporting that the book is not in the library.
- The Sync Books subtitle in File Transfer names only what the sync server takes: "Reading progress for every book" for Storyteller and other progress-only servers, instead of always mentioning stats and clippings.
- The sync conflict screen names the chapter each position is actually in when several chapters share one file, instead of the first chapter in that file.
- `Download all` no longer appears on the Storyteller Authors, Collections and Series lists, which hold no books.
- Going back in the Storyteller library and other OPDS catalogs returns to the row you opened instead of the top of the list.

## [v2.0.0] - 2026-11-24

### Added

- Support BOOX Picco and EEGO Reader A4 with touch, frontlight controls, and USB Drive support. Picco also supports its slide switch and tilt page turns.
- Connect a reader to a computer running a compatible version of Inky to sync reading progress over USB. Reading stats and clippings can also sync using the computer’s internet connection.
- Sync a selected EPUB’s progress or XTC’s reading stats from Library or File Browser. Sync Books under File Transfer covers the entire SD card. Both folder and whole-card sync include XTC stats, and compatible servers batch folder requests.
- Use `Sync Reading Stats` or `Sync Clippings` to sync those independently of reading progress. After the initial catch-up, stats uploads send only changed books. Clippings sync both ways across local EPUBs.
- Configure the sync server type and custom authentication headers. Compatible servers can receive ISBN, ASIN, and series metadata when sharing is enabled.
- Track active reading time by local day and see today’s total and a 7-day average under This Device. CrossPoint Sync can combine daily reading and streaks from multiple devices while keeping local totals separate.
- Browse OPDS 2 JSON catalogs, groups, facets, descriptions, and indirect EPUB links alongside Atom feeds. OAuth and LCP fulfillment are outside the supported subset (CrossPoint #3629).
- Preview scrollable OPDS book descriptions before downloading and discover searches through linked OpenSearch descriptions. Search can use Basic authentication when requested, with credentials withheld from the initial request.
- Set each OPDS server’s download folder and optionally use its filenames to match reading progress across devices. Downloads fall back to the chosen filename format when the option is off or the server supplies an unsafe or missing name.
- Enable SD card plugins in `Settings > System` and open Plugins from Home. Plugins support browser interfaces, on-device catalogs, sign-in, and download folders. The optional Plugin Hub discovers, installs, and updates compatible plugins. Hold Confirm or long-press an installed plugin to open its uninstall prompt (CrossPoint #4100).
- Install and edit interface language packs from SD. Missing strings fall back to English. Browser editors and release downloads use a versioned English template and compatibility catalog.
- Download Azerbaijani, Bosnian, Bulgarian, Indonesian, Norwegian Bokmål, and Persian for the interface. Only English is built in.
- Install, update, or remove EPUB hyphenation packs. English is built in, and affected book layouts rebuild after a pack changes.
- On your first upgrade to v2.0.0, What’s New explains how to install interface languages and hyphenation packs. It also shows where to enable SD card plugins and sync reading stats and clippings with CrossPoint Sync. Reopen the screen from `Settings > System > Release Notes`.
- On ESP32-S3 readers, install static OpenType fonts from SD or the web uploader, including CFF fonts with .otf or .ttf extensions. EPUBs can also use embedded publisher fonts, including Adobe-obfuscated fonts, through `Off`, `Ignore Body Font`, and `All Text` modes. Variable fonts and collections remain unsupported (CrossPoint #3646, #3717).
- Render EPUB drop caps, borders, shading, fieldsets that span pages, preserved whitespace, and more CSS selectors. Scalable fonts support mixed sizes within a line, and X3/X4 scale their loaded bitmap fonts for larger publisher text (CrossPoint #3891).
- Choose grayscale or black-and-white EPUB images independently of text smoothing, globally or per book. EPUBs also display non-interlaced GIFs, using the first frame of an animation. The web uploader can keep embedded fonts when optimizing an EPUB.
- Choose Normal, Dark, or Darker text with smooth edges and add ruled lines in three shades to EPUB and plain-text books. EEGO has a two-tone text option.
- Adjust word spacing from −4 to +4 and character spacing from −5 to +5, with live previews in Reader settings and the in-book Font menu. When `All Text` is set for Publisher Fonts, the font name is displayed as the reader Font Family.
- Drag EPUB text selection handles on touch devices and use the floating Look Up and Clip toolbar.
- StarDict dictionaries can be read directly from compressed files with a matching uncompressed index, including alternate spellings and long definitions.
- Open chapter selection from a shortcut, Quick Action, or touch gesture in EPUB and XTC. See the current chapter in the button reader menu and X4 Pro drawer, jump to a percentage in XTC/XTCH, and quickly see finished EPUBs and XTCs by their checkmarked icons in the File Browser.
- Set text size and choose Icon + %, Icon Only, or % Only for each status bar. Hide either reader bar while keeping its slots, or center its items in one row with a separator. Chapter Progress Percentage is available for either bar on-device and in web settings.
- Calibrate screen edges in `Settings > Display > Screen Calibration` to keep content clear of the bezel. Calibration stays with the device when changing SD cards.
- Use Home/Reader shortcuts on touch devices, assign separate long-press actions to the front Left and Right buttons, and assign Rotate Page 180° to more buttons and chords. Existing shared long-press assignments carry over.
- Option to toggle menu navigation to the old legacy mode vs. the new directional mode.
- On supported devices, adjust Tilt Sensitivity or use either tilt direction to advance one page.
- Swipe left on File Browser, Library, or bookmark rows to reveal Delete. The reader asks before removing an item (adapted from CrossPoint #3712).
- Use a UI Fallback Font for missing menu and dialog characters, independently of the reading font.
- Layer a transparent sleep image over the current book cover with Cover Overlay (CrossPoint #3770).
- See hardware, display, firmware, FreeInk SDK revision, storage, and memory details in About. Export local support JSON with selected diagnostics and preferences. Optional EPUB overrides are anonymized, and identifiers, credentials, and reading history are excluded.
- Choose whether holding a word opens its definition, saves a clipping, or shows the action toolbar. Dictionary lookup tries other installed dictionaries when the selected one has no match (#966).

### Changed

- `Settings > System > KOReader Sync` is now `Sync Server`. Reading Stats and Clippings are opt-in under `What to Sync` and require server support.
- English is the only built-in interface language. Download other languages through Language settings. On PSRAM-equipped devices with small factory data partitions, including X4 Pro, language and hyphenation packs can use an SD cache without repartitioning.
- Battery display is now set per status bar and carries over the old Hide Battery % preference.
- Page buttons act on press when they have no long-press action. The reader’s long-press threshold is now 600 ms (down from 700 ms).
- Home appears with fewer refreshes after wake, closing a book, or leaving a menu. Cover grids use less temporary memory and refresh once after missing covers are prepared. Home, Library, and sleep screens avoid unnecessary reading-progress cache writes (adapted from CrossPoint #3848).
- Large EPUBs index, open, and resume faster through fewer SD reads, larger writes, quicker stylesheet and font preparation, and smaller chapter-cache directories. CJK books benefit from faster SD-font preparation. Percentage jumps skip preceding-chapter scans, and S3 defaults to Incremental indexing while honoring saved choices.
- EPUB layout reuses CSS and font data and uses less temporary memory for parsing, line breaks, and chapter anchors. X3/X4 read fewer glyphs from SD, S3 can prepare upcoming text while idle, and TXT indexing releases its scratch memory when done (CrossPoint #3948, #4040, #4118, #4126).
- Decode monochrome covers, boot images, and sleep images faster. Lyra Carousel can reuse one cover decode for both background thumbnails. EPUB pages without text skip text smoothing, and display-sized optimized images skip a redundant copy. PSRAM devices can decode JPEGs and PNGs without temporary SD extraction when memory permits.
- Save EPUB progress with fewer SD writes. Periodic reading-stat checkpoints run after five minutes of active reading and wait for a one-second pause after page input and rendering. Session-end, sleep, and restart saves still run.
- Move OPDS Browser into File Transfer. Refresh Calibre upload progress every four seconds and reserve two WebSocket connections for File Transfer.
- Use clearer web dialogs, dropdowns, and upload feedback. Plugin files skip redundant transfers through ETags, and plugin automation waits until a job starts to allocate job storage (CrossPoint #3984, #4090, #4193, adapted from CrossPoint #4085 and #4288).
- Make dictionary lookups quicker, move definition pagination to the bottom right, and add a close button on touch devices. Use side-by-side number pads in landscape and consistent labels for covers, time sync, shortcuts, and loading.
- Reduce font lookup and kerning memory use and validate TTFs faster. Tuned firmware builds omit unused Arduino, Bluetooth, and Zigbee components (adapted from serialx and CrossPoint #3831, #3838, #3857).
- Reopen EPUBs with many chapters faster by reading cached chapter offsets together.

### Fixed

- Fix an occasional reboot when putting an X3 or X4 to sleep with plugins enabled (#973).
- Index EPUBs faster when many table-of-contents entries point to the same chapter file or chapter files are stored out of reading order.
- Credit EPUB and XTC reading to the correct local day across midnight. Preserve live stats if a save fails, retry updates after SD errors, and finish pending saves before sleep, reader restart, or USB Drive handoff.
- Preserve unreadable stats and offer to restore them from a verified backup. Keep daily, manual, and clockless backups separate and prune numbered backups in the correct order beyond 999.
- Sync EPUB positions more accurately in bare body text, nested markup, deep chapters, and the first chapter. Use the configured Document Matching method and each book’s render-mode cache, accept percentage-only positions, and skip uploads when a position cannot be mapped. Return to the original Library or File Browser view after context-menu sync (CrossPoint #3923 and #4472, CrossInk #853).
- Keep highlights tied to the original EPUB passage after changing font, spacing, orientation, or layout, including tight line spacing. Sync stable source positions, upgrade verifiable older clippings, and preserve nearby text and ruled lines (#893, #931).
- Preserve words split across styles at high character spacing and keep authored hyphens in partial EPUB clippings (#968).
- Use less temporary memory when assembling EPUB clippings, with no change to saved text.
- Preserve clippings and bookmarks across failed loads and interrupted rewrites. Open long bookmark lists with less memory and recover missing book titles and authors after moving EPUBs to Read (#892, #945).
- Keep publisher CSS working in low memory. Preserve spacing in long paragraphs, center chapter ornaments and image-only paragraphs as intended, align grouped headings and subtitles, and honor hidden section breaks (CrossPoint #3875 and #4032, CrossInk #856 and #940).
- Fix EPUB drop caps with nested spans or mixed-case selectors and keep words intact as text returns to full width. Honor body text size, align fallback glyphs, and draw image-backed dividers (adapted from CrossPoint #4173, and CrossInk #962).
- Keep words intact across EPUB text chunks and nested quotes or headings, with the latter adapted from yassine-cc (CrossInk #844 and #886). Wrap at dashes without splitting dash runs (adapted from Phạm Bình An, CrossPoint #3883) and render thin, hair, and other Unicode spaces without missing-character boxes.
- Match TrueType, OpenType, and SD-font measurements to the drawn text and preserve CrossPoint’s normal word spacing on import. Honor more publisher heading sizes within the SD-font memory budget and avoid repeated reads when indexing mixed-size text. Affected EPUB layouts rebuild automatically (CrossPoint #3985 and #4431, the latter adapted from gkaindl, and CrossInk #952 and #954).
- Keep the selected SD font after temporary load failures, retry font downloads by touch or button, and report incomplete lists. Damaged glyphs display as blanks with a reinstall warning. Builds without a custom font host download from GitHub Releases (CrossPoint #4091 and #4101, CrossInk #855).
- Include more currency and letterlike symbols, the minus sign, and combining accents in generated Latin-ext SD fonts (Stefan VanBuren, CrossPoint #3801, and CrossPoint #4358).
- Prevent page-turn crashes while EPUB chapters load or at the end of a book. Open EPUB Contents at the current subchapter, resolve links to chapters with duplicate filenames, and keep protected EPUBs readable after moving or renaming (adapted from CrossPoint #3946, #4472).
- Keep EPUB images detailed in Dark Mode and on redraw. Preserve pale artwork, inline PNGs, and text edges on illustrated pages, and use portrait dimensions in the web uploader. Retry image sizing with a lower-memory fallback, discard failed image cache writes, and regenerate affected progressive JPEG covers (YACP 4bfcfb4, CrossPoint #3918, and CrossInk #907).
- Fit and crop custom sleep BMPs correctly, including small images on X3, and preserve detail when scaling large sleep and boot images. The sleep shuffle picks up new files after SD or USB copies and cycles through the entire set without immediate repeats, including across sleep and restart (adapted from CrossPoint #4185 for CrossInk #925).
- Preserve Dark Mode in Page Overlay sleep and suppress the extra shortcut it could trigger. Clear retained sleep images when X3 wakes without a Quick Resume frame, limit Sunlight Fading Fix to supported X3/X4 panels, and fall back to a full refresh on SSD2677 Sticky displays when previous-frame memory is unavailable.
- Avoid an X4 Pro startup crash after KOReader sync and stabilize X4 battery readings across page turns (#904, #938).
- Restore bottom-edge Home swipes outside books, allow page-turn taps near reader screen edges, and carry a touch selection onto the next page when a held finger drifts slightly. Add a touch Select button to the Nearby File Transfer folder picker (#850).
- Recognize French contractions and distinguish dictionary words or alternate spellings that share long prefixes. Honor page-turn power shortcuts in definitions and keep book text clear of button hints.
- Keep reader previews usable in landscape and on touch devices, measure top margins from the header, and keep settings clear of the version footer.
- Show Sleeping and slow-open Loading feedback, keep the reader awake for slow OPDS download results, and prevent redraw races during Calibre naming, OPDS navigation, and settings popups.
- Keep device and web settings in sync for Cover Grid availability and show complete web shortcut lists. Confirm Reset TTF Defaults and report save failures. Ask before setting a sleep cover from the image viewer and show complete translated prompts (CrossPoint #3994, #4097).
- Keep system resource folders out of Library regardless of name casing while retaining ordinary TXT and Markdown books.
- Make large and interrupted book, font, and WebDAV transfers more reliable. Resume or restart safely, use less memory during HTTPS and OPDS downloads, and restore the X3/X4 catalog position after completion or cancellation. OPDS releases partial catalogs on errors and explains authentication, cross-origin, server, and connection failures (adapted from FreeInk SDK #154 and #155 via CrossPoint #4167, and CrossPoint #3872).
- Connect to TLS 1.3 servers using SHA-384 certificate signatures.
- Keep File Transfer responsive when uploads or browser requests stall or fail. Remove incomplete uploads, preserve files after failed WebDAV replacements, report failed copies and web settings saves, and route captive-portal probes without intercepting WebDAV writes (CrossPoint #4472).
- Keep web dialogs open when a selection drag ends outside them, keep font notifications visible while scrolling, and normalize accented filenames on upload and duplicate checks (adapted from CrossPoint #3931, #3961, #3984).
- Retry saved Wi-Fi after scanning, and show clear Forget and Cancel choices on button devices.
- Keep multibyte network names and masked password previews intact (CrossPoint #4079, #4106).
- Keep Nearby and firmware transfers responsive during storage checks and let USB waits yield to other tasks. Preserve serial screenshots and pre-crash logs, including after low-power USB interruptions (CrossPoint #3737).
- Hide tilt controls when the sensor cannot support page turning or fails its startup check, while keeping saved preferences (CrossPoint 8fc2b66 and #4078).
- Make EPUB highlight handles easier to grab and keep them following your finger across lines during e-ink refreshes, including when you lift to look up or clip the selection.
- Reduce repeated SD card reads when indexing EPUBs with ruled lines and a custom reader font.
- Dither EPUB illustrations only after resizing, with separate output for Gray and B&W (including Night Mode).
- Readest and other plugins can send several queued reading sessions on one sleep instead of one per sleep.
- Preserve existing books, fonts, settings, and reading positions when SD saves or transfers are interrupted. Keep USB Drive mounted while the computer sleeps and finish pending writes before ejecting.
- Explain SD card startup errors and show how to reconnect the card or check its filesystem.
- Make reading progress sync more reliable on large SD libraries. Reuse saved book paths to avoid repeatedly scanning the card.
- Keep large EPUB drop caps sharp by drawing them at their intended size.
- Show the Back button hint while viewing EPUB footnotes on button-only readers.
- Releasing Power after starting Picco no longer selects a menu item on the first screen.

## [v1.6.1] - 2026-10-03

### Added

- Assign a physical-button-only Home/Reader shortcut that returns from nested reader menus directly to the open book, and otherwise returns Home.
- Turn reading stats tracking on or off for the whole device or individual EPUB and XTC books, while keeping saved history and Time Left estimates.
- Assign separate short-press and long-press actions to the Left/Up and Right/Down side buttons; existing side-button layouts migrate to matching individual actions.
- Assign a side-button shortcut to flip the reading screen 180°, alongside clockwise and counterclockwise turns.
- TTF font support on ESP32-S3 devices. Whole-point sizes from 8pt to 22pt will be automatically available.
- Library replaces Recent Books with a searchable book list, and adds various book metadata sort options.
- Assign Library to power, long-press, button-chord, Home-button, or Quick Actions shortcuts to open the book list directly.
- Customize the top and bottom reader status bars separately, including item positions and progress bars, in EPUB, TXT, and XTC books. Each bar can be previewed where it appears while reading.
- Assign actions to upward and downward slides along either screen edge on touch devices.
- View a selected book's reading stats from its Library or File Browser action menu.
- Reset a book's reader settings from the in-reader Settings tab.
- View chapter pages and book progress in the X4 Pro frontlight drawer while reading.
- Add a Cover Grid Home theme on devices with PSRAM, showing the current book and six recently opened books.
- Show small EPUB images within the surrounding text line instead of separating them from the paragraph.
- Sort web portal files by name or size, browse folder images from the preview, and control file dialogs with Enter and Escape.
- OPDS catalogs show category book counts and clearer folder names.
- EPUB headings and whole text blocks can use different font sizes with built-in scalable fonts and TTF fonts on ESP32-S3 devices.
- Add a Display toggle to swap Library and File Browser on the Minimal and Dashboard home screens.
- Choose Clock, Date, Battery, or Empty for the left, center, and right of the Display status bar; dates are also available in reader status bars and follow the selected date format.

### Changed

- Set Power short-press and long-press to Sleep, Wake, or Sleep/Wake separately; holding Power can always wake the device. Chord shortcuts and the home button can also now sleep the device.
- Brightness and warmth gestures now respond while you drag, with longer swipes allowing finer one-point adjustments.
- Text drawing resolves clipping and screen rotation once per glyph, reducing work when painting menus and book pages.
- Library reuses its index on return visits and after waking from sleep, and refreshes after file changes instead of scanning the card every time.
- Home reads saved EPUB progress and chapter metadata without opening or indexing the book, and stops saved-item checks after the first file.
- Optional EPUB background work yields immediately when rendering is busy, keeping input polling responsive.
- SD-card fonts share identical character lookup tables across styles, reducing memory use and repeated card reads.
- EPUB reader menus now share five tabs across devices. X3, X4, and X4 Classic gain live font and margin previews, Reading Stats, and in-book transfer options.
- The on-screen keyboard now uses wider outlined keys with clearer spacing on touch and button devices.
- Long status titles shorten faster when they do not fit the screen.
- Leaving an EPUB or TXT reader releases rebuildable font buffers for other screens.
- Global reader spacing and margin controls now show a live text preview on touch and button devices; the font preview also includes the Latin sample text.
- Font previews now separate the sample text from the font name with a horizontal line.
- Menu buttons now follow the device layout: Left/Right switch tabs and Up/Down select rows in reader menus and global settings.
- The KOReader Sync progress choice now shows remote and local progress as clear cards with large percentages, progress bars, and an "Ahead" marker on the further position.
- Saving unchanged reading statistics and session state avoids unnecessary SD card writes.
- Large secure downloads reuse their receive buffer to reduce repeated allocations.
- The web portal uses less firmware space when the pinned esbuild minifier is available.
- Built-in fonts use less firmware space while preserving their supported characters, ligatures, kerning, and rendered appearance.
- SD-card reads keep filesystem metadata cached separately from book and font data to reduce repeated card access.
- Repeated EPUB progress saves avoid rewriting identical positions and Home percentages.
- Restoring a position in a long EPUB chapter reads its page lookup table in small batches.
- Library searches skip reading completion history for books that do not match the search.
- Library scans count the books found so far and can be cancelled with Back or a tap, keeping the previous Library. A card with more books than the Library can hold now says so instead of reporting a generic failure.
- Library keeps book metadata as each EPUB is read, so a cancelled or interrupted scan resumes where it stopped instead of starting over.

### Fixed

- Touch keyboards keep up with faster typing by polling during screen updates and avoiding extra key-highlight redraws.
- File Transfer choices no longer appear preselected when opened on a touch device.
- EPUB paragraphs now inherit first-line indentation from HTML and body styles while retaining paragraph-level overrides.
- Saved clipping lists now show a scrollbar when more clippings are available below the visible rows.
- EPUB Safe Mode no longer pins inherited fonts and page layout as personal book settings.
- The X4 Pro Home button now steps back through dictionary lookup, chapter selection, and nested settings instead of jumping to Home.
- OPDS downloads now use the first listed author for filename templates when a catalog also lists translators or other contributors.
- Retain the CSS spacing supplied by empty inline spans.
- Improve stability when connecting to Wi-Fi for update checks and KOReader authentication on X4 Pro.
- Crash reports now identify the primary CPU core, show task names when available, preserve both cores' backtraces, and include the firmware ELF hash needed to decode them.
- Release clipping index memory after closing a book or clearing its clippings.
- Keep clipped text, exported excerpts, and chapter titles on complete characters when shortened.
- Keep clipping-selection button hints from covering book text.
- Changing a reader font with incremental indexing now returns after the current reading position is ready, instead of waiting for the whole chapter to be re-indexed.
- Release builds use the pinned PlatformIO core during nested ESP-IDF configuration.
- Adding the sleep moon to the last screen no longer flashes white in night mode.
- Waking the reader skips the intermediate loading icon refresh.
- Screenshot folder names keep complete non-English characters when shortened.
- Longer power-on instructions wrap on the finished update screen.
- Sticky now records periodic heap and PSRAM statistics over its ROM logging path.
- RTL EPUBs use reading-order swipe and tap directions.
- Korean text keeps natural syllable spacing when justified and wraps by word.
- Footnote choices can be selected directly on the reading page, with a list fallback for links without a visible target.
- Changing global font or page layout settings from the pull-down panel on touch devices now updates the open book when it inherits those settings.
- KOReader authentication now rejects unexpectedly large server responses to avoid crashes.
- EPUBs rewritten with alternate XML namespace prefixes now open normally instead of jumping straight to End of Book.
- Global font previews load all letters and punctuation in the Latin sample instead of showing missing-character diamonds.
- Touch keyboard key hit-testing no longer waits for a screen refresh on devices with TTF support.
- Touch keyboards show consistent brief key feedback while keeping fast typing responsive.
- Server connection errors during manual stats uploads no longer appear as Wi-Fi failures.
- Folder progress sync follows the global Smart or Ask setting and rebuilds missing book metadata instead of silently skipping saved progress.
- Skip a failed book during folder sync and continue with the remaining books, with failed books counted in the summary.
- Carousel Home screen reuses cached cover artwork after reading and prepares other positions only when viewed, while keeping progress, reading time, and menu choices current.
- Sleep entry skips unnecessary pauses. PSRAM devices show independent sleep screens before saving reader progress, and Direct grayscale images skip an unused decode.
- Renaming books in the web portal preserves reading progress, stats, bookmarks, clippings, reader settings, and cached content.
- Side-button Orientation Aware, optional keyboard layouts, and the XTC reader's touchscreen and reading stats settings now show toggle switches instead of Yes/No or On/Off labels.
- In-book setting choices now open with the current value highlighted and visible, including fonts and font sizes.
- Changing the Home theme or UI scale through the frontlight drawer no longer leaves overlapping covers or stale controls.
- Fix filename-based KOReader sync failing at split-chapter boundaries in optimized EPUBs that already contain sync mapping data.
- Quick Resume wakes without a full-screen clearing flash when the saved page can be restored.
- Discard stale SD-card cache contents after a failed read to prevent incorrect reads or later writes.
- Back and Home can cancel an active HTTP book or font upload and remove its incomplete file.
- BMP images with extended headers now use the correct palette colors, and incomplete palettes are rejected.
- Touch gestures remain responsive while File Transfer is serving requests.
- Closing a settings submenu restores its row and scroll position.
- The image viewer redraws correctly after menus and the frontlight panel close.
- Previous-page and chapter shortcuts do nothing when already at the beginning of an EPUB or XTC book.
- Reader shortcuts and the frontlight panel save the current reading position before flows that can restart the device.
- Short upscaled images are cached after decoding instead of being repeatedly decoded on refresh.
- OPDS asks before replacing books, validates completed downloads, checks available space, and preserves the old book if a transfer or replacement fails.
- Holding Power to wake from sleep no longer also opens Quick Actions or runs a reader shortcut.
- Recently opened Library books appear without waiting for a full scan, and books with saved history remain in the recent list.
- USB Drive restarts preserve the frontlight state.
- German date-setting labels are translated.
- EPUB metadata indexing uses bounded scratch memory for books with very large chapter counts.
- OPDS pagination returns to the parent catalog correctly, and rename dialogs keep file extensions outside the initial selection.
- Correct X3 battery capacity calibration when the fuel gauge still uses its factory default or an oversized learned capacity.
- Reopen EPUBs on the last page read after following in-book links, and retain the three most recent Back destinations across closing, sleep, and KOReader sync. Transient footnote previews still return to their immediate reading page.
- On X4 Pro and Sticky, Library indexes up to 32,767 books instead of failing on cards with more than 4,096.
- On X3 and X4, Library also indexes up to 32,767 books. Sorting uses the SD card once a library outgrows a fixed memory buffer, so a large library uses no more memory than a small one.
- Keep EPUB text visible after changing TTF rendering options through the frontlight drawer settings.
- Preserve reading time already accumulated when turning off EPUB or XTC reading stats.
- Editing reading stats dates from the frontlight drawer or the XTC reader menu no longer counts the current session's reading time twice, and closing the drawer keeps this session's page turns and reading pace.
- EPUB text re-lays out after changing TTF rendering options from the frontlight drawer even when leaving with the Home/Reader shortcut.
- Support the second X4 Classic display panel variant.
- The frontlight drawer stays within the screen at large UI scales.
- Nested EPUB paragraphs and blocks keep inherited bold and italic styles.
- Sync Progress from the File Browser shows one loading notice and returns to the same folder and selection.
- Keep saved clock and date status-bar positions when the clock is temporarily unavailable at startup.
- Stay in Settings if there is not enough memory to open TTF Rendering.
- Translate month names in Library date headings and device dates.

### Security

- OPDS and download logs hide URL tokens, fragments, and embedded credentials.

## [v1.6.0] - 2026-09-21

### Added

- EPUBs with stable page numbers can jump directly to a specific stable page from the reader menu.
- Hidden folders can be created using the web file manager now when prefixed with a dot.
- Choose whole numbers, one decimal, or two decimals for the book progress percentage in status bar settings.
- Two-finger Screen Rotation can be turned off in Settings > Controls > Taps & Gestures on multi-touch devices.
- Go to % and Go to Stable Page use a numeric keypad for typing an exact destination, including decimal percentages. Touch devices use the keypad exclusively; button-only devices keep the slider by default and hold Confirm/Select to switch to the keypad.
- Files can be renamed from the File Browser action menu while keeping reading progress, bookmarks, clippings, and recent-book entries linked to the new name.
- Firmware builds can include only selected UI languages to reduce flash usage while preserving English fallback.

### Changed

- PNG, XTC, and image-dithering scratch buffers use fewer heap allocations to reduce fragmentation.
- The shared settings catalog keeps its initial allocation instead of retaining unused vector capacity.
- SPI SD-card transfers are batched through the ESP32 hardware FIFO for faster reads.
- SD-card font prewarming releases temporary lookup buffers before allocating large glyph bitmaps.
- UC8179 grayscale images use a slightly longer waveform for stronger midtone separation.
- EPUB image preparation writes extracted data in chunks and reuses two cached images on PSRAM readers.
- Font menus and the web portal use a persistent catalog that loads one family's details at a time, preventing crashes with larger font collections.
- Web portal pages reuse browser-cached content after checking for firmware updates.
- Rapid queued EPUB page turns defer text anti-aliasing and image loading until the final page, making intermediate turns faster.
- Grayscale sleep screen images use the panel's direct grayscale waveform where supported, which folds the base frame into the grayscale pass instead of refreshing the screen separately first.

### Fixed

- The web EPUB optimizer now accepts books that use standard Adobe or IDPF font obfuscation, while leaving DRM-protected books unchanged.
- Frontlight schedule time pickers now use the compact number keypad from Go To screens.
- X4 Classic's left/right tilt direction labels now match the physical page-turn direction.
- Touch keyboards no longer show button-only hold and navigation hints.
- The web settings page no longer offers the Up + Down shortcut on devices that cannot use it.
- OPDS Wi-Fi selection and search entry stay awake while the user is actively choosing or typing.
- USB Drive exits cleanly when a connected host is unplugged without ejecting first.
- EPUB ordered lists show numbers, respect marker-free styles, and retain their container indentation.
- EPUB chapter layout releases rebuildable font caches first, reducing low-memory failures on X3/X4.
- KOReader Sync uploads retain exact text-node positions, including zero offsets and UTF-8 text.
- Saved clipping highlights now retain Focus Reading's custom-font glyphs instead of showing replacement characters.
- EPUB dictionary lookup can select an individual part of a hyphenated word.
- Short Power-button frontlight and touchscreen shortcuts in EPUB books no longer run the configured long-press action.
- Silent restarts now preserve the frontlight state instead of applying wake or schedule settings.
- The Home button now returns from Status Bars to the previous menu instead of leaving the reader.
- OPDS book downloads can follow secure redirects without sharing catalog credentials with the download host.
- Larger EPUB stylesheets work on PSRAM readers, including rules that hide duplicate images.
- JPEG-heavy EPUBs can use PSRAM for decoding on supported readers, leaving internal memory available for reading.
- Importing CrossPoint settings preserves tap and swipe modes without carrying over a stale reader touchscreen lock.
- Saved clippings no longer highlight unrelated single words at page boundaries when matching text after a layout change.
- Quick Lock sleep now respects the configured short Power-button wake behavior.
- Quick Lock now clears when the device wakes after an automatic sleep timeout.
- EPUB content marked with the HTML hidden attribute no longer appears in the reader.
- EPUB paragraphs without source indentation no longer gain a synthetic first-line indent.
- End-of-book selection remains consistent during concurrent redraws.
- Image dithering reports low-memory failures instead of aborting during buffer allocation.
- The debugging monitor plots CrossInk heap and PSRAM logs separately; ZIP failures identify the affected EPUB entry.
- Many progressive JPEG images that store brightness and color in separate scans now render instead of appearing blank.
- PNG sleep overlays preserve four evenly spaced grayscale levels on supported displays.
- Exiting Calibre Wireless on X4 now returns Home with one clean screen refresh instead of repeated blank flashes.
- Manage Fonts no longer crashes after Wi-Fi connects on ESP32-S3 readers.
- Editing font settings from the top drawer's global settings within a book now applies those changes when no per-book font settings exist.
- Per-book reading stats now write to a backup file first.
- Paragraph-alignment previews remain available on text-heavy pages instead of disappearing when the preview sample is full.
- Quick Actions assignments stay visible in button-combo settings, and X4 Classic can use the Up + Down shortcut.
- Sync Progress from the reader menu opens KOReader setup when credentials have not been configured.
- Button-combo settings no longer offer Sleep because the same combo cannot wake the reader.
- EPUB variation selectors no longer appear as missing-glyph boxes after otherwise supported symbols.
- Cancelling Word Spacing on button readers no longer briefly changes the slider value.
- The File Browser now displays decomposed Hangul and accented filenames copied from macOS correctly.

## [v1.5.1] - 2026-09-10

### Added

- Xteink X4 Pro and X4 Classic support, including device-specific firmware and USB Drive access; X4 Pro also supports direct USB file transfers.
- The built-in EPUB optimizer can keep cover art in color while still resizing it to a reader-safe baseline JPEG.
- Custom BMP boot screens, selected in the File Browser or rotated from `/bootscreen` or `/.bootscreen`; sleep screens can also be selected from any folder.
- Quick Lock, assignable button combinations, and shortcuts for Previous Page and Nearby Position Sync. Quick Actions can also be assigned to Power + Up and X4 Pro Home-button gestures.
- Configurable touch page-turn gestures, pinch-to-resize text, two-finger rotation and swipe actions, and a tap-to-hide reader status bar.
- Selectable keyboard layouts, switchable from the keyboard's language key.
- Clippings from dictionary lookups on touch devices, plus selection of text inside EPUB tables.

### Changed

- Touch EPUB readers use a half-height, five-tab menu. Sticky opens the menu with a swipe up and book details with a swipe down; X4 Pro frontlight controls include reading stats and reader shortcuts.
- Screen margins have separate Top/Bottom and Left/Right controls, adjustable up to 200 pixels.
- Night Mode applies system-wide on ESP32-S3 devices; frontlit readers can disable periodic full-screen refreshes.
- Waking keeps the sleep screen visible until the reader or Home is ready, unless a custom boot screen is enabled.
- Font choices show available point sizes, Download Fonts replaces the font-manager label, and Wi-Fi passwords are visible during entry.
- Reader controls, shortcut pickers, touch targets, and File Browser settings are easier to reach; Book Options is last in the button reader menu.
- EPUB indexing, image decoding, fonts, and reading-state updates use fewer resources; the web optimizer prefers natural boundaries when splitting chapters.

### Removed

- The undocumented X4 Pro power-button double-click frontlight toggle.
- Built-in reader-font emoticons and hand gestures; SD-card fonts retain emoji fallback support.

### Fixed

- Clipping highlights stay aligned after font changes, retain multi-paragraph text, and remain readable in Dark Mode. Selection stays on its final page, and browsing saved clippings responds reliably.
- Dictionary lookup respects landscape controls and selected fonts, handles repeated lookups more reliably, and returns to the reader cleanly when dismissed.
- EPUB tables retain column widths and wrap long labels; mixed-direction text, Arabic/Persian shaping, ruby annotations, and footnote styling render correctly.
- EPUB contents links, split-chapter navigation, footnote resumes, and end-of-book exits preserve the intended reading position.
- Large EPUBs, image pages, and SD-font preparation recover more safely from limited memory and SD read errors.
- XTC/XTCH page turns no longer overlap, tables of contents show all entries, and covers retain their grayscale detail. TXT font-size controls and Home progress work reliably.
- Quick Resume, custom sleep images, transparent overlays, and X3/X4 wake refreshes avoid blank screens, grid artifacts, and lingering images.
- Long-press shortcuts no longer trigger an extra action on release; Quick Actions, Quick Lock, and Dark Mode shortcuts respond consistently.
- Touch scrolling, page gestures, font-download cancellation, and reader settings behave reliably across orientations and UI scales.
- KOReader Sync preserves orientation and settings, handles missing remote positions, and avoids repeated screen flashes during network transitions.
- Nearby sync, OPDS search, file listings, and image actions handle input and errors more reliably; Calibre Wireless shows the full IP address.
- S3 sleep, charger detection, and power-button wake behavior are more reliable. USB Drive recovers from storage failures, USB transfers avoid watchdog errors, and updates reject firmware for a different board.
- Book-specific settings stay separate from global defaults, and Recent Books and KOReader credentials survive network restarts.

## [v1.5.0] - 2026-08-08

### Added

- X4 Pro readers can lock the Home button while reading, with a Power-button shortcut to toggle it.
- End-of-book suggestions can now be opened directly by tapping their rows on touch devices.
- Quick Actions lets readers assign up to five favorite reader commands to one Power, Back, or Menu shortcut.

### Fixed

- EPUB tables now lay out a row at a time in both Incremental and Full Section indexing, keeping regular tables readable without whole-table buffering.
- Touch support for Seeed Studio Sticky
- Nearby File Transfer can send EPUB, TXT, XTC, XTCH, PNG, and BMP files directly between two CrossInk devices without a Wi-Fi network.
- Recent Books and image-file long-press actions can send files directly to a nearby CrossInk device.
- Dictionary lookup and lookup history
- EPUB books can use a dedicated SD-card dictionary font while keeping a different reader font.
- EPUB books can set a dedicated dictionary font size independently of the reader font size.
- Dictionary font and size defaults can be set globally from Settings > Reader > Font Options, with per-book choices still taking precedence.
- Reusable dictionary SD-font builder with IPA coverage and per-family ZIP packaging
- RTC-enabled devices can now choose the date format and numeric separator shown in headers from Settings > System > Device.
- The web EPUB optimizer now splits oversized chapters into memory-friendlier sections before sending them to the reader.
- Reader indexing can now use `Incremental` or `Full Section` mode globally or per book; changing modes keeps the current chapter readable and applies when the next chapter needs indexing.
- Look Up Word can now be assigned to short- and long-press Power button shortcuts.
- EPUB readers can now choose from five word-spacing levels, from normal through extra-wide.
- EPUB inline-image pages on X3 now use the grayscale-aware display base before the image grayscale overlay, reducing the moment where images appear too dark before settling.
- EPUB publisher small-caps styling now renders ASCII lowercase text as smaller capital letters without needing extra font files.
- When incremental EPUB indexing runs out of memory at the first unindexed page, the reader now silently restarts once and resumes the book with a fresh heap.

### Changed

- PSRAM-equipped readers now keep EPUB grayscale and image-cache working buffers in external memory, preserving more internal RAM for layout and reducing repeated SD reads on image pages.
- Reader font sizes now persist as actual point sizes, keeping the closest matching size when font families or installed files change.
- SD-card fonts now include the built-in reader fallback stack for common symbols, emoji, and selected CJK glyphs while retaining Noto Sans fallback coverage.
- Downloadable SD-card fonts are now rendered with the same darker anti-aliasing as the built-in reading fonts.
- Full-section EPUB indexing now prepares one-page chapters and direct jumps to a chapter's last page, while avoiding repeated checks after the next chapter is ready.
- EPUB grayscale rendering now reuses its 8 KB strip buffer across stable pages, reducing repeated heap allocation and release during long reading sessions.
- Reading progress is now saved in batches during ordinary page turns, immediately after layout changes, and when leaving a book, reducing repeated SD-card writes without carrying stale pagination into the next session.
- SD-card font discovery now waits until a custom font is selected or font settings are opened, reducing SD-card work during normal startup with built-in fonts.
- EPUB page turns using SD-card fonts now prepare the next page's glyphs while the reader is idle.
- Dictionary lookups now reuse open index files for stem matching, reducing repeated SD-card work after a miss.
- The web file manager now batches directory listings into fewer network packets, improving large-folder response time.
- Firmware releases now identify the supported device type: X3/X4 or Seeed Sticky.
- Image-heavy EPUB chapters now index by reading image headers first and extract each full image only when its page is shown.
- EPUB books with repeated byte-identical stylesheets now parse each unique stylesheet only once when building caches.
- SD-card fonts now reuse their page-sized glyph buffers, reducing heap fragmentation during long reading sessions.
- Firmware builds now prioritize usable heap over oversized system timer stacks and maximum WiFi throughput, leaving more memory for reading and network operations.
- Downloaded-font size range options now show their actual point-size ranges instead of firmware build names.
- KOReader Sync and authentication, OTA updates, and OPDS browsing now restart into a lightweight network mode that leaves reader and Home data unloaded, providing more contiguous memory for WiFi and secure connections.
- The web file manager can now delete non-empty folders recursively and, when hidden files are shown, remove hidden or system-managed SD card items after confirmation.
- SD-font, OPDS catalogs, and other unneeded settings now stay out of memory while reading unless their settings are open.
- EPUB books can now keep more saved clippings without loading every clipping's text into memory while reading.

### Removed

- The font download manager no longer offers a Download All action; fonts can still be downloaded individually or updated together.

### Fixed

- Book menu tab navigation, popup scrolling, customized Reading Stats hints, and short button presses after low-power mode now work reliably.
- Sleep screens now honor the current orientation, avoid X4 transition flashes, fall back to a valid wallpaper when needed, and handle low-memory image decoding without rebooting.
- Choosing Set Cover uses the selected image in place, and Home no longer repeatedly generates missing EPUB covers.
- Finished-book suggestions are now collected before an EPUB is moved to `/Read`.
- Manage Fonts now opens and scans large catalogs more safely on X3/X4, reports low-memory failures instead of restarting, and returns to Font Options when cancelled.
- Network screens refresh cleanly on X4; long errors wrap correctly; saved Wi-Fi networks and KOReader connections recover more reliably after restart or a missing address.
- Translated Wi-Fi and clock labels no longer truncate text or time values, and clock sync no longer risks a reboot while saving settings on memory-constrained X3/X4 devices.
- KOReader Sync no longer crashes during time setup, re-triggers while connecting, or loses precise EPUB positions; CrossPoint-only data stays on the official CrossPoint Sync server.
- Firmware updates reject images for the wrong chip family, and saved Wi-Fi settings safely handle concurrent access and corrupted values.
- EPUB opening, reflow, and background indexing now handle fragmented memory more safely, retry recoverable work, remain responsive to input and setting changes, and show useful errors instead of rebooting or silently returning Home.
- Low-memory EPUB grayscale and sleep rendering now fall back safely without leaving stale display content.
- Full-section indexing preserves more memory for large chapters and cancels speculative work on page turns, keeping the reader responsive.
- SD-card font and clipping work now release temporary data at the right time, preserving memory for reflow, dictionary use, covers, and thumbnails on X3/X4.
- EPUBs with book-specific built-in fonts no longer load an unnecessary global SD-card font, and custom fonts retain ligatures.
- EPUB styling choices apply before style caches load; CSS-heavy books use less temporary memory; and disabling Embedded Style consistently skips unused stylesheet work.
- EPUB layout now keeps CJK ruby and spaces, Russian paragraph continuations, Focus Reading, underline/strikethrough runs, and right-to-left text correct.
- EPUBs with flowing `<br> ` elements, image-led or decorative chapter headings, unsupported images, and dense final pages now lay out without excess gaps, clipping, dropped images, or misleading low-memory warnings.
- EPUB footnote and cross-reference previews now show complete notes, including targets in the middle of a paragraph.
- Saved EPUB positions, clipping highlights, and selections now stay accurate after font, orientation, or indexing changes; selections also remain readable in dark mode and on memory-tight pages.
- Dictionary misses can switch dictionaries without leaving the reader, and dictionary read failures now report an error instead of a false “not found.”
- Reader popups, KOReader Wi-Fi labels, Lyra battery headers, and the sleep message now remain correctly oriented and positioned.
- Manual refreshes preserve EPUB and TXT text anti-aliasing; XTC and XTCH status bars show the configured time-left estimate.
- Watchdog panics with captured diagnostics open crash reporting, while reset-only events return normally; power-button wake timing no longer depends on SD-card startup.
- The web file manager and uploads now handle simulator/device ports and stalled connections safely; unsupported settings stay hidden, and the optimizer removes empty chapter stubs without breaking table-of-contents links.

## [v1.4.0.1] - 2026-07-28

### Added

- Updates to support Xteink device detection so the correct display panel driver is used.

## [v1.4.0] - 2026-07-10

### Added

- Dashboard UI theme for the Home screen, showing the current book cover and reading stats.
- Nearby Position Sync for sending or applying the current EPUB position between two CrossInk devices over ESP-NOW.
- Web EPUB optimizer support for CrossInk location metadata, so optimized EPUBs can keep better progress and stable page numbers.
- Reading Stats support for XTC and XTCH books, including reader menus, Home and sleep screen stats, mark finished, delete stats, and preserving stats when clearing book caches.
- Web file manager image previews, so PNG, JPEG, BMP, GIF, and WebP files can be viewed inline before downloading.

### Changed

- Large EPUBs, SD-card font-heavy books, and cover thumbnails now open, index, and generate more reliably under low-memory conditions.
- Home and sleep screens now load more cover and thumbnail data only when needed, reducing reader startup work and reusing cached cover data where possible.
- Built-in reader font choices have been reduced to Lexend Deca and Bitter, reducing firmware size while keeping fallback glyph coverage.

### Removed

- Teensy firmware builds are no longer produced for releases or release candidates.

### Fixed

- EPUB render-mode and Safe Mode toast messages now clear reliably, even when the reader is low on memory.
- EPUB Reading Stats no longer drops unsaved page-turn counts after viewing the stats screen mid-session.
- KOSync is more reliable with many SD-card fonts installed, reducing low-memory failures during secure sync requests and uploads.
- Web file manager actions now handle filenames with special characters safely and reject unsafe rename characters before saving.
- Auto Turn interval settings and related action prompts opened from long-press shortcuts now stay open after releasing the shortcut button.
- EPUB footnote previews no longer show clipped status-bar labels or misleading reader progress indicators, and clipping selection now works from footnote previews.
- Font selection no longer reopens the font preview after choosing a font.
- EPUB chapters with stale publisher style data now rebuild it instead of opening without the book's styling.
- Large SD-card font EPUBs no longer overlap characters after font or line-spacing changes, and clipping selection can fall back to a built-in UI font when needed.
- EPUB cover and thumbnail generation is more reliable with custom SD-card fonts selected and optimized books under low-memory conditions.
- Web EPUB optimizer now preserves more PNG and SVG artwork on-device, including transparent PNGs, dividers, and images in malformed or XML-declared chapters.
- Unsupported SVG images in EPUB chapters are now skipped silently instead of triggering low-memory image warnings.
- Nearby Position Sync now silently restarts back into the reader after using ESP-NOW, matching other WiFi sync flows and reducing post-sync memory fragmentation.
- EPUB page cache loading now uses fewer small heap allocations, reducing fragmentation-related reader failures.
- EPUB grayscale page turns on X3 now use the grayscale-aware display base, reducing the moment where new text appears too dark before the anti-aliased overlay finishes.
- EPUB chapters with many inline anchors, footnote links, malformed XHTML, large publisher styles, or SD-card fonts are less likely to fail or get stuck on the indexing screen.
- EPUB opening and image rendering now recover from more low-memory conditions instead of rebooting, including landscape image pages and books that need lighter render modes.
- EPUB clipping selection now follows right-to-left line order when selecting Hebrew and other RTL text.
- Lyra Carousel no longer shows a blank carousel after returning from WiFi-related File Transfer screens and moving between the menu row and book row.
- Generated SD-card font packages now include the same core glyph coverage as built-in reader fonts.
- Manage Fonts no longer crashes while loading or reloading large SD-card font lists.
- Minimal Home no longer swaps to another recent book when returning from Settings when Back button is mapped to the first button.
- Cancelling a font download now stops on the first Cancel button press instead of needing several presses.
- The `Inverted` sleep cover filter now keeps book covers unchanged on Minimal and Dashboard sleep screens while switching the background to white.
- Rare EPUB open or thumbnail crashes during ZIP decompression are fixed.

## [v1.3.4] - 2026-06-24

### Added

- File Browser now indexes large SD-card folders so directories with many books can be browsed without loading every filename into memory at once.
- EPUB text clipping with saved highlights, clipping lists, and Kindle-style `/My Clippings.txt` export.
- `Create Clipping` is now available as a reader shortcut for short/long Power, long-press Menu, and long-press Back actions.
- Per-book EPUB options for font, layout, styling, reading aids, and render modes, including `CrossInk Default`, `Balanced`, and `Light` modes for difficult books.
- Arena allocator (`lib/Memory/Arena.h`) for burst-then-discard allocation patterns - reduces heap fragmentation during EPUB parsing and page layout over long reading sessions.
- Optimized EPUBs now store location metadata at `META-INF/x-locations.json`.
- X3 SD-card writes now use the RTC for file timestamps when the clock is available.

### Changed

- The EPUB reader menu now splits the growing menu into 3 screens, labels per-book settings as `Book Options`, and avoids showing duplicate `Orientation` controls.
- The `Inverted` sleep cover filter now flips Minimal and Reading Stats sleep screens to black text on a white background.

### Fixed

- Quick Resume no longer shows a blank page after EPUB next-chapter indexing.
- Calibre Wireless transfer status no longer stacks the last received-file message on top of the upload percentage.
- X3 Tilt Direction now labels left/right choices as `Left-Right` and `Right-Left`, with existing left/right preferences migrated to keep the same physical tilt behavior.
- EPUB layout now honors publisher page-break CSS, avoids stretching justified spaces before closing punctuation, and keeps large CSS rule sets in a smaller disk-backed lookup cache.
- EPUB first-open conversion now uses more compact OPF manifest lookups and streams cover-wrapper parsing to avoid large temporary heap buffers on books with huge manifests.
- EPUB chapters that run out of memory now retry with `Balanced`, `Light`, and final `Safe Mode` rendering before showing an error, apply the same fallbacks during next-chapter pre-indexing, and let book action menus reset a book's reader settings if Safe Mode still cannot open it.
- EPUB reader font-size changes now restore the current chapter position by content instead of jumping far backward after re-indexing.
- Reading Stats now use the reader's last live book time-left estimate instead of showing a separate fallback estimate.
- Per-book reading stats now migrate compatible legacy `stats.bin` files into the `stats_v5.bin` flow instead of resetting when only the old filename exists.
- Lyra Carousel Home menu rendering now avoids extra label allocations that could crash builds under low memory.
- Lyra Carousel Home cover refresh no longer risks a reboot when memory is tight after returning to or selecting a recent book.
- EPUB image-heavy chapters no longer risk a reboot while saving their reading cache under low memory.
- TXT readers now stay open when pressing a page-turn button at the end of the file.
- Long-press reader shortcuts that open another screen no longer close or confirm it again when releasing the shortcut button.
- RoundedRaff's header battery icon and percentage now sit lower to avoid clipping at the top edge.
- Lyra Carousel now keeps the Home header current when rendering the menu or restoring cached carousel frames, preventing stale battery and clock values while navigating between books.
- Web file manager multi-delete now handles larger selections without failing after a small batch.
- Portuguese EPUBs now use Portuguese hyphenation rules instead of leaving long words unhyphenated when Hyphenation is enabled.
- Progressive JPEG EPUB covers now render more smoothly in generated cover and thumbnail BMP assets.
- EPUB section layout now flushes long text runs earlier when Focus Reading or Guide Dots are enabled, reducing low-memory failures on difficult books.
- Footnotes in EPUBs with very large shared notes sections no longer cause long stalls when opened.
- Firmware updates now follow GitHub asset redirects before streaming the install.
- Tiled grayscale rendering now serializes display transfers on the shared SPI bus to avoid display glitches during SD activity.

## [v1.3.3] - 2026-06-13

### Added

- `File Browser Display` in `Settings >  System >  Files & Cache` for choosing one-line or two-line file browser rows across all themes, while preserving Minimal users' existing two-line display on upgrade.
- `Hide File Extension` in `Settings >  System >  Files & Cache` for expanding file-browser filenames by hiding the right-side extension label.
- Device Name in Settings > System > Device for customizing the KOReader Sync and Nearby Stats Sync device label.
- Additional shortcut options and new ability to add custom shortcuts for Long-press Back Action.
- Delete Reading Stats actions in the EPUB reader and book action menus for clearing one book's stats without deleting its cache.

### Changed

- CrossInk settings now save to `/.crosspoint/crossink-settings.json`, with a one-time fallback migration from `/.crosspoint/settings.json`, so switching between firmware builds is less likely to reset preferences.
- The X3 clock visibility setting is now phrased as `Hide Clock`, with existing `Show Clock` preferences migrated to the matching hide behavior.

### Fixed

- RoundedRaff's date shown in settings now sits lower on X3 devices instead of overlapping the battery.
- Clear Bookmark List now asks for confirmation before deleting a book's bookmarks.
- Clear Reading Cache now preserves per-book reading stats while continuing to leave all-time reading stats untouched.
- Moving finished EPUBs to `/Read` now consistently preserves reading progress, per-book stats, bookmarks, and resume state.
- Book settings option lists now return to the submenu they were opened from when pressing Back.
- Lyra Carousel now refreshes its cached Home icon row after OPDS, Reading Stats, or Bookmarks icons appear or disappear.
- KOReader Sync failure screens now wrap long error messages and shut down WiFi cleanly before returning to the book.
- Sleep Screen > Cover now generates the current book cover on demand instead of falling back to the dark sleep screen when the setting is changed after opening a book.
- File Browser now previews PNG images instead of trying to open them as EPUBs, and hides common macOS and Windows metadata files.
- File Browser now refreshes immediately after falling back to the root folder from a stale saved path.
- File Browser now stops loading oversized folders before low memory can crash the device and shows a memory error instead.
- TXT reader long-press Power page turns now work when Long Power Button is set to Page Turn.
- SD-card font read failures no longer risk a reboot while cleaning up the failed file read.
- Page Overlay sleep screens no longer force EPUB chapters to re-index after waking.
- Page Overlay sleep screens now use the current screen as the overlay background outside the reader instead of trying to rebuild a stale book page.

## [v1.3.2] - 2026-06-10

### Added

- Current date in the top-right Settings header on X3 devices.
- Dark Reader Mode for EPUB and TXT reading screens, plus shortcut actions for the power button and front-button long press.
- File Browser long-press folder action for choosing a custom sleep-image folder instead of only `/.sleep` or `/sleep`.
- Expanded X3 Reading Stats, including streaks, time charts, editable dates, all-time backups, reset controls, an idle-time threshold, and the `Minimal Stats` sleep screen.
- `Reset Reading Pace` in the EPUB reader menu when Time Left is enabled, for clearing only the time-left pace estimate while keeping book reading stats.

### Changed

- Display, Reader, and Controls settings now open list menus instead of cycling through options one by one.
- The X3 clock visibility setting is now phrased as `Hide Clock`, with existing `Show Clock` preferences migrated to the matching hide behavior.
- Reading time and time-left pace tracking now ignore page intervals longer than the configured idle-time threshold.
- Web portal pages now use shared templates, stylesheet, and logo assets, reducing on-device page size and improving browser caching.
- Already-cached EPUBs now open directly to the first page without an extra book-loading popup refresh.
- Reader font-size choices now show point sizes like `10 pt` instead of names like `Tiny`.

### Fixed

- Inverted reader menus now honor orientation-aware side-button navigation.
- EPUB book time-left estimates now wait for more session pace samples and use a progress-based floor after pace data exists, reducing swings from unusually short or long pages.
- Deleting an EPUB book cache now preserves that book's reading stats and pace data.
- X3 clock settings now have clearer UTC offset editing, and `Sync Date/Time` can use saved WiFi networks automatically.
- Home, Lyra Carousel, WiFi setup, and SD-card font flows now release memory more aggressively to avoid freezes or crashes on constrained builds.
- Vietnamese settings labels no longer show replacement diamonds after generated translation offsets shifted.
- KOReader Sync now lands correctly at chapter starts and shows more specific connection guidance.
- EPUB bookmarks saved under the old unstable path hash now show up again, including for books moved to `/Read`.
- SD-card font downloads now use versioned direct S3-hosted HTTP endpoints with CRC validation, avoiding GitHub release redirects and ESP32-C3 TLS stalls when loading the font catalog.
- EPUB text blocks now keep the book's alignment style when an inline image appears before the text.

## [v1.3.1] - 2026-05-28

### Added

- EPUB reading-position improvements, including bookmark anchors, bookmark preview snippets, and optional chapter/book time-left estimates.
- Nearby Reading Stats sync with separate totals for this device and all synced CrossInk readers.
- Per-server OPDS filename settings so downloaded books can use either Author - Title or Title - Author.
- EPUB render heap diagnostics that include the largest allocatable block, not just total free heap.

### Changed

- Moved the X3 reader clock into a new top-centered status bar and moved clock settings to Settings > System > Device.
- Reworked Display, Reader, Controls, in-reader options, and larger System settings groups so related options open as submenus.
- Improved OPDS and font download responsiveness by reducing progress-update overhead and temporarily disabling WiFi power saving during transfers.
- Book selection now shows a loading popup before EPUB indexing or cache loading begins.
- Delayed the automatic finished-book prompt until the reader leaves the chapter where they reach 99%.

### Fixed

- WiFi settings screen now keeps the displayed MAC address consistent with the router-visible WiFi address.
- Reader UI issues with inverted menu button hints, Lyra Carousel popups, and Auto Page Turn interval persistence.
- Web uploads and KOReader Sync progress saves now preserve progress, stats, settings, and valid resume data for refreshed book files.
- OPDS low-memory handling now shows a specific parser-buffer memory message and releases SD-card fonts before catalog loading.
- EPUB cache, CSS, table, SD-card font, and allocation failure paths now recover, retry, or stop cleanly under low memory instead of opening unstyled pages, failing unnecessarily, or risking a reboot.
- EPUB text with invisible word-joiner characters no longer shows replacement diamonds for missing font glyphs.
- Clarified the low-memory EPUB image warning so it says some or all images may be missing.

## [v1.3.0] - 2026-05-21

### Added

- Back/Cancel support while downloading books from OPDS catalogs.
- Recent Books long-press menu in both List and Grid views with delete, cache delete, completion, and remove-from-recents actions.
- Minimal sleep screen option that shows the current book cover and reading progress on a dark background.
- More detailed WiFi connection debug logs for scans, selected networks, status changes, disconnect reasons, and timeouts.
- 9pt `Itty Bitty` reader font size, plus build flags for omitting Itty Bitty and Large reader font assets in size-constrained firmware variants.
- In-reader confirmation message when a shortcut turns tilt-to-turn on or off.

### Fixed

- WiFi and OPDS connection-flow edge cases: manual Settings connections now show the connected status before continuing, copied or corrupted saved-password files are rejected before use, OPDS retries show loading before requests, and large OPDS feeds fail safely under low memory instead of rebooting.
- Reader and Home UI polish issues, including landscape status-bar settings, missing Vietnamese labels, File Browser and Lyra Carousel icon alignment, cover thumbnail artifacts, and duplicate Home progress/stat loading.
- EPUB cache and low-memory handling now use stable cache folder keys, migrate older cache folders where possible, rebuild stale section caches, lay out very long text blocks earlier, stream table fallback content when heap is tight, and clarify the warning text.
- Sleep-entry, network, and SD-card font download reliability improvements: cached sleep-screen assets are reused, OPDS pages idle normally after load, the X3 tilt sensor sleeps outside the reader, WiFi power saving is disabled during transfers, WebDAV stack usage is lower, longer stalls are tolerated, interrupted font files are retried, and active reader fonts are freed when needed.
- Remaining reader service edge cases, including an XTC chapter selector crash on memory-constrained builds, SD-card font size selection, SD-card font-size shortcuts skipping manually installed sizes, and KOReader Sync login compatibility with self-hosted servers that return valid JSON on success.

### Changed

- Modified upstream "page-as-sleep" behavior into a new `Sleep Screen >  Quick Resume` option, which also keeps `Quick Resume on Timeout` on, and renamed the timeout-only toggle.
- Improved reader and browser menu behavior by moving the Footnotes shortcut above Select Chapter, wrapping long book titles in action menus, and reducing progress-screen repaint work during OPDS and SD font downloads.

## [v1.2.11.1] - 2026-05-15

### Changed

- Removed Medium font size from `xlarge` build to get it below the size limit

### Fixed

- Lyra Carousel is now included by activating the build flag `DCROSSINK_ENABLE_LYRA_CAROUSEL=1`

---

## [v1.2.11] - 2026-05-14

### Added

- New personal theme: "Minimal"
- Custom sleep timer picker so `Time to Sleep` can be set from 1 to 30 minutes instead of cycling fixed presets.
- In-reader Controls shortcut for customizing buttons without leaving the book.
- Bookmark cleanup shortcuts: hold Select on a bookmark to delete it, or hold Open on a book in Bookmarks to clear that book's bookmark list.
- Confirmation message after deleting a book's cache from the reader or File Browser.
- File Browser long-press action for deleting an EPUB or XTC book's cache.
- Downloaded-font size range setting so SD-card fonts can use compact, default, or large point-size sets.
- File Browser long-press action for marking EPUB books as finished or unfinished.

### Changed

- Hardened deep sleep entry by shutting WiFi down before waiting for the power button to be released.
- Raised the web file-transfer filename limit from 100 to 150 bytes so longer uploaded filenames are preserved.
- Made the in-reader Reader Options menu include the same Reader settings and actions as Settings > Reader.
- Split SD-card font descriptions and supported languages into separate lines in the font download screen.

### Fixed

- Inline EPUB images no longer disappear in landscape when their bottom edge slightly overlaps the screen margin.
- Reduced unnecessary low-memory image suppression for JPEG-heavy EPUB chapters and added CSS heap diagnostics during chapter rebuilds.
- Allowed wider inline JPEG images in EPUBs to render when they still fit the total pixel and heap safety limits.
- SD-card font picker no longer reopens immediately after selecting a font from Settings > Reader > Font Family.
- In-reader font-size changes now work for SD-card fonts.
- In-reader SD-card font changes now rebuild the current EPUB page layout consistently.

## [v1.2.10] - 2026-05-11

### Added

- `Recent Books View` setting so the dedicated Recent Books screen can switch between the classic list and a 3x3 cover grid.
- More flexible reader controls, including orientation-aware front/side button settings, nav-only or all-button front inversion, tilt page turn shortcuts, and side-button long-press rotation actions.
- Per-session auto page turn interval picker with values from 5 to 120 seconds.
- File Browser Home/Back long-press action for toggling hidden files and folders.
- EPUB rendering and diagnostics improvements, including visible `<hr> ` separators and heap logs around section rebuilds, image extraction, page serialization, and sleep-cache rebuilds.
- Reader font coverage for block redactions, black-square ornaments, Greek category letters, and turned-comma punctuation (PR #104).
- Simulator tools for testing sleep/wake behavior and smoke-testing common screens and EPUB reader menus.

### Changed

- Reduced Controls settings section spacing so the grouped controls fit better on X3 screens.
- Made front reader long-press actions trigger when the hold delay is reached while normal page turns still trigger on release.
- Used the fast EPUB spine/TOC indexing path for books with 300+ spine entries so heavily split books build `book.bin` faster on first open.
- Allowed the web file manager and WebDAV to browse dot-prefixed hidden files when hidden files are enabled, matching the device file browser.

### Fixed

- Reader button and shortcut behavior, including X3 power-button wake filtering, folder delete long-press timing, and WiFi scan/connect screens that could not be exited while work was in progress.
- RoundedRaff home-menu, keyboard, and button-hint rendering issues so Settings remains reachable and compact labels no longer overlap or disappear.
- Font and glyph handling now reduces persistent SD-card font advance-cache memory, releases optional font caches before image extraction only when heap is tight, and shows a visible replacement symbol when compact UI fonts lack `U+FFFD`.
- KOReader Sync authentication diagnostics and an in-reader sync crash, including clearer handling when a server or proxy returns non-JSON content.
- EPUB text rendering for redactions, whitespace-only XHTML text nodes, simple black CSS span backgrounds, list bullets in `<li> <p> ...</p> </li> ` items, and very long base64-like text runs.
- EPUB image, thumbnail, and section-rebuild stability so image-heavy chapters use less temporary memory, scale images more reliably, avoid stale dimensions, and suppress optional image work earlier under heap pressure.
- EPUB low-memory and cache safety now skips optional next-chapter indexing and sleep-page cache rebuilds when heap is tight, fails safely with a malformed-book warning and Home exit path, rebuilds incompatible fork-written caches, and handles low-memory CSS parsing, truncated SD writes, invalid serialized strings, and failed temp-cache promotion.
- Home no longer crashes after clearing reading cache when the source EPUB cache is missing.
- Reader prewarm behavior now skips image decoding, keeps mixed-style font glyphs cached together, and avoids section rebuilds for render-quality-only option changes.
- Concurrent render/storage crashes are avoided by serializing `GfxRenderer` scratch-buffer access, shared SPI bus access, and failed SPI lock cleanup.
- Recent Books, EPUB/XTC thumbnail caches, deleted-folder metadata, and XTC cover scaling now keep cached book data in sync and grid covers fill their slots correctly.
- Simulator build configuration now lets SDL2 and simulator-provided network/OTA shims compile cleanly.

---

## [v1.2.9.1] - 2026-05-03

### Changed

- Cleaned up EPUB table rendering by removing synthetic row/cell labels and defaulting table cells to readable left alignment
- Allow simple EPUB tables with full-width note rows so a single `colspan` cell spanning the whole table no longer forces the entire table back to paragraph fallback

### Fixed

- Power-button shortcut conflicts outside the reader so reader-only actions fall back to `Confirm` while Sleep, Refresh, Screenshot, Sync Progress, and File Transfer remain real power actions.
- Potential crash when using `Go to %` in EPUBs.
- Potential crash when entering sleep with Page Overlay enabled if the cached EPUB page data is invalid.
