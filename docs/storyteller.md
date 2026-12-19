---
title: Storyteller
nav_order: 7.5
---

# Storyteller

[Storyteller](https://storyteller-platform.dev/docs/welcome) is a
self-hosted server that aligns ebooks with their audiobooks. CrossInk can
browse and download your Storyteller library and keep your reading position in
sync with Storyteller's phone app, including its read-aloud player.

> This fork has been tested on an Xteink X3 and in the simulator. The other
> readers have only been run in the simulator.

## Set up

1. Open **Settings > System > Sync Server**.
2. Set **Server Type** to **Storyteller**.
3. Set **Sync Server URL** to your Storyteller address, for example
   `http://192.168.1.20:8001` or `https://storyteller.example.com`. With no
   address entered, the reader uses `http://storyteller.local:8001`.
4. Sign in in one of two ways:
   - **Link with code** (recommended). The reader connects to Wi-Fi and shows
     an address, a short code, and a QR code. Sign in to Storyteller on your
     phone or computer, then open the address and enter the code, or scan the
     QR code. Once you approve, the reader shows **Linked as** your account
     name. No password is stored on the reader.
   - **Username** and **Password** of your Storyteller account.
5. Optional: choose **Authenticate** to check that the reader can sign in.

Notes:

- **Link with code** needs a Storyteller version with device sign-in (2.12.0
  beta 3 or later). Older servers show that they cannot link by code; use the
  password instead.
- A link lasts as long as a Storyteller web sign-in (30 days). When it
  expires, sync, Authenticate and the Storyteller library say so; choose
  **Link with code** again. Background downloads pause and keep their place.
- Changing the server address or type, or entering a different username or
  password, removes the link.

## Browse and download

Once Storyteller is set up, **File Transfer > Storyteller** opens your library.
There is no separate OPDS server to add.

The menu offers **Search**, **Currently Reading** (books with the Reading
status in Storyteller), **Recently Added**, **All books**, **Collections**,
**Reading status** (To read, Reading and Read), **Series**, and **Authors**.

Lists show 25 books a page. The header shows which books a page holds (for
example `51-75 of 994`), Down past the last book loads the next page, Up past
the first loads the previous one, and **Go to page** jumps to a page number.

- Books are saved in `/Storyteller/<letter>/`, for example
  `/Storyteller/A/Ada Reed - Title.epub`, so no folder holds the whole
  library (large folders are slow on SD cards). The letter is the first of the
  file name, which starts with the author; accented letters go under their
  base letter, digits under `0-9`, anything else under `#`. If you set a
  download folder in the OPDS settings, it replaces `/Storyteller`.
- Selecting a book opens its page: the cover (see below), a few facts from
  Storyteller (your reading status and progress, size and page count, series,
  collections, year, language and tags) and the description. **Download**,
  **Read** (when the book is on the card) or **Cancel** (while it waits in the
  queue) does the rest, and **Prev Book** and **Next Book** move through the
  list. Books already on the card show **Downloaded** in the list. After a
  download, the reader offers to open the book right away.
- **Download all (N)** queues the books on the page shown that are not on the
  card yet; move to the next page and use it again for the rest. When
  Storyteller has both a plain ebook and a read-aloud copy of a book, the
  plain ebook is downloaded. Books with only a read-aloud or audio copy are
  skipped.
- To delete from the reader, hold Select for a second on a downloaded book,
  or on the **Download all** row to delete that page's downloaded books. Both
  ask first. When every book on a page is downloaded, the row becomes
  **Delete downloaded (N)**.
- Books already in the top folder (or your download folder), from before the
  letter folders or copied there by hand, count as downloaded and are not
  saved again.
- Two different books with the same title and author both download; the
  second gets the start of its Storyteller id in its file name, for example
  `Ada Marsh - Harbor Lights [548968b1].epub`.
- Downloads run in the background while you keep browsing. The header and the
  first row of the Storyteller menu show progress. Leaving the screen pauses the queue;
  **Resume downloads** continues where it stopped, and books that failed are
  offered again.
- Large libraries (thousands of books) stay quick: whether a book is on the
  card comes from CrossInk's download record, not a search of the folder.

### Covers

- **X4 Classic**: book lists and book pages show covers. Storyteller sends
  covers as WebP, which the X4 Classic can decode. Covers are fetched once at
  the size they are drawn and kept on the card. A list falls back to text when
  the server refuses cover requests, or after three cover downloads in a row
  fail.
- **X3 and X4**: lists are text only, to save memory. A book's page shows its
  cover once the buttons rest for a second. These readers show JPEG and PNG
  only, and ask the server for those. Only the
  [Storyteller server fork](https://github.com/andre5542/storyteller#server-changes)
  (its `main` branch and `ghcr.io/andre5542/storyteller` image) sends JPEG;
  that change is not part of Storyteller itself yet, so with any other server
  the page shows no cover. When a cover can't be shown, the reason is written
  to `/.crosspoint/download_log.txt`.
- **Other readers** (X4 Pro, Sticky, EEGO A4, Picco) show no Storyteller
  covers.

## Sync your position

Use **Fetch Progress** or **Push Progress** in the reader menu, a shortcut set
to **Sync Book**, or **File Transfer > Sync Books**, as with any sync server.
**Auto Sync** in **Settings > System > Sync Server** can sync when a book
opens, when you leave it, or both; see the [README](../README.md). This needs Storyteller 3 (upstream's current beta) or the
[server fork](https://github.com/andre5542/storyteller#server-changes);
Storyteller 2.14 and older don't have the progress address the reader uses.
With plain Storyteller, books that only have a read-aloud copy can fail to sync
with a server error; the fork answers "no position" instead. Positions are exchanged as KOReader XPointers, so
Storyteller can carry them to its read-aloud and audiobook players and back.

- Books downloaded from Storyteller are recognized automatically. Other copies
  are matched by title the first time they sync.
- A position from another edition, or from the read-aloud copy, that points to
  a chapter this copy does not have is placed by its percentage.
- When a book's status is empty or To read, Storyteller marks it Reading when
  you sync a position below 98%. At 98% or more it marks it Read.

## Reading stats

Reading stats work as usual for books from Storyteller and are kept on the
reader. Applying a synced position does not add pages or reading time.

Storyteller does not store reading stats or clippings, so with Storyteller as
the sync server those stay local. You can still share all-time totals with a
nearby CrossInk reader; see [Reading Stats Sync](reading-stats-sync.md).

## Troubleshooting

- **The Storyteller entry is missing from File Transfer**: set **Server Type**
  to Storyteller and sign in (link or password) first.
- **The link address does not open on the phone**: the phone must reach the
  same address as the reader. If Storyteller reports `localhost` or `0.0.0.0`,
  the reader shows the address you entered instead.
- **"This book is not in your Storyteller library"**: download the book from
  the Storyteller menu, or give both copies the same title.
- **"Your Storyteller link has expired"** (usually after a month): choose
  **Link with code** again. Queued downloads resume with **Resume downloads**.
