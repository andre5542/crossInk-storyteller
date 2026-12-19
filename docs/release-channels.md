# Release channels (CrossInk firmware)

Every push to `main` builds the firmware
(`.github/workflows/storyteller-firmware.yml`) and publishes it as a **Nightly**:
a GitHub *pre-release* titled `Nightly <version>`, tagged `v<version>.<run>`
(for example `v2.0.0.57`). Nightlies are untested. The release marked
**Latest** is **Stable**.

## On the reader

`Settings > System > Advanced` has **Online Updates** (on by default) and **Update Channel**. The Picco has no online updates.

| Channel | What `Check for Updates` offers |
| --- | --- |
| Stable (default) | The release marked Latest (`/releases/latest`). Pre-releases are ignored. |
| Nightly (untested) | The highest version among the newest releases of any kind (`/releases?per_page=10`), including pre-releases. GitHub does not list releases by version (a promoted Latest release comes first), so the reader compares versions itself. |

Either way a build is only offered when its four-part version is higher than
the installed one, and its sha256 is checked. Going back to Stable does not
downgrade: the next stable release newer than what is installed is offered.

## Promoting a nightly to stable

After testing a nightly, run Actions > **Promote release** > Run workflow.
Leave `tag` empty to promote the newest pre-release, or give a tag. It clears
the pre-release flag, marks the release Latest and renames it
`Storyteller <version>`. No rebuild, so Stable is the exact file that was
tested. (Ticking "Set as the latest release" when editing the release on
GitHub is equivalent.) **Run workflow** on `Storyteller firmware` with
`stable` ticked publishes a fresh build straight to Stable.

Pruning keeps the newest five `v*.*.*.*` releases and never deletes the
current stable release.

## Important

A reader with an older firmware, or on Stable, only moves when a release is
promoted. The release that first contains this setting must therefore be
promoted so that devices can pick it up.
