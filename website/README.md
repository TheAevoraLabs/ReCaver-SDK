# Aevora Labs website

The [public site](https://theaevoralabs.github.io/ReCaver-SDK/site/) lives exclusively in the site directory of gh-pages. Keep the root updater page and every distribution path intact.

## Build

Use Python 3.12+, OpenSSL 3 and Git on Linux. The generator uses the standard library and local assets, with no package installation or dependency cache. From a clean checkout of main run the following.

```sh
git fetch origin gh-pages
git worktree add --detach ../distribution origin/gh-pages
cd website
python3 -m unittest -v
python3 build.py ../../distribution out
python3 -m http.server 8080 --bind 127.0.0.1 --directory out
```

Choose a fresh output path each time. After reviewing, run `python3 guard.py ../../distribution out` against that disposable checkout. This composes the full Pages tree. Inspect `git -C ../../distribution diff --stat` and untracked files. Only site/ may change. Normally publish by dispatching **Refresh Nexus website** from main. Run `python3 check_live.py ../../distribution` against the published revision for an HTTP integrity check.

## Maintenance

* sources.py verifies the unmodified envelopes with Waygate public keys, then parses desktop JSON, Android records and Store JSON. Add new editions in PRODUCTS, platform mapping in PLATFORMS and descriptions in pages.py. Review feed scope, signature and packaging tests before enabling a new schema. Artifact sequence selects the release, independently of catalog sequence. Expired or withdrawn records have no current download. Reconcile public GitHub Releases by tag, name, size and available digest. The archive uses publication time, skips drafts and includes only recognized public product tag families. Extend the allowlist for new product families.
* Store ZIPs are hashed directly. Co-Ops author and ARM64 metadata are scoped to the inspected package digest. New listings need no website edits. No publisher keys are used. An API or signature error stops generation. Investigate a shrinking release index before revising the guard.
* Add articles in content.py, include navigation in layout.py and register new data pages in build.py. Include headers are indexed from Git. The page shell, CSS tokens and small progressive enhancement script are shared. Links are relative. The project-level robots file cannot control host-root crawling.
* The main workflow reconciles every six hours, on release publication or edit, source and docs pushes and manual dispatch. Catalog writes on gh-pages, including token-generated events, are picked up by reconciliation. It uses the existing branch publisher and requests a Pages rebuild after a bot push. No second deployment artifact. Never force-push. See [GitHub Pages builds](https://docs.github.com/en/rest/pages/pages#request-a-github-pages-build).
* initial-pages.sha256 is the pre-launch inventory. New updater publications legitimately change hashes. Each run snapshots the current full checkout before composition and checks it again afterwards. Unexpected files in site/, changed managed files, missing original paths or a concurrent push stop publication. Resolve against a fresh checkout. Restore previous website source with an ordinary reviewed revert and dispatch again. Never roll back the whole publication branch.

## Provenance

[Waygate at 5d6da96](https://github.com/TheAevoraLabs/CaverWaygate/tree/5d6da96395caee3e22381d1b0199384e4f2af994) provides assets/waygate-dusk.webp, docs/screenshots/home.png and store.png (resized to 1000px WebP quality 84), and public keys assets/trust/{stable,beta}.der and assets/store.der converted to PEM. See static/Waygate-COPYING.txt. QA screenshots show this site using those assets. Bree Serif Regular and OFL.txt from [Google Fonts](https://github.com/google/fonts/tree/main/ofl/breeserif) under SIL OFL. Crest and line icons drawn for this site. The Ruby Touch scene is a linked official editor screenshot pinned to 3d82b030de494a037b576fa2e550b809638e21bc. Mod icons come from the existing public catalog. No game archive, bitmap font or proprietary texture extraction.
