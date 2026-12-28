# Nexus engineering checkpoint

Commissioned December 28, 2026 during the final days of the second ChatGPT Plus subscription era, before RES. Astra 6.3 worked on a temporary legacy Fedora workstation while the primary development machine was under repair.

See [maintainer instructions](README.md) and [original production inventory](initial-pages.sha256). Source baseline 1b95de9421680c83c88a9dfd3b045fbb28e54b9b. Distribution baseline e7065416b7439afcb0debbb4b1442a7853c4a9d7. Staged full tree 8aa787651daa3c11daaa6ab95fcf5dd69c1bc019. All 22 original files passed SHA-256 comparison after composition. The original root notice remains in place.

Local qualification used the GitHub API snapshot, full distribution checkout and SDK tree. Twelve pages, 1,087 references, 587 header links, 37 public releases, two listings and eight channel records. All nine signatures passed. Android stable expired. Six unit tests covered pagination, filtering, failure handling, expiry, tampering and namespace separation. Headless Firefox captures show [desktop](qa/desktop.webp), [mobile](qa/phone.webp) and [tablet](qa/tablet.webp). The scene image is an editor view. No gameplay was captured. No physical device, screen reader, or full binary download test. Local results do not establish an HTTP deployment. Verify the GitHub Pages run and use check_live.py from the corresponding checkout.

## Publication receipt

The [site](https://theaevoralabs.github.io/ReCaver-SDK/site/) went live on December 28, 2026. Source a35872e42222c6ad4e5ca2408b3638285156b8b8 and automation 217a08c0fbc56b491655ed2e0c72e2a1b804f230 are on main. Publication 330c09879b286a74f9c7ec74bd0dbecf4807ddda adds 26 site files on gh-pages. The GitHub tree matched the locally composed tree. All original paths retained their Git blob identities and modes. A second local generation matched the entire generated directory byte for byte.

[Pages deployment](https://github.com/TheAevoraLabs/ReCaver-SDK/actions/runs/52343739913) succeeded. [Refresh and live verification](https://github.com/TheAevoraLabs/ReCaver-SDK/actions/runs/52343705492) requested the build and passed the HTTP comparison against the publication checkout. This covers 26 site responses and 21 original public files including mods/catalog and all eight update catalogs. The .nojekyll marker is checked in Git only. Local DNS was unavailable. The runner performed these HTTP checks. Nine 360px headless Firefox page probes passed width, menu and Escape checks, with search and filter checks on the four searchable pages.

The active workflow is .github/workflows/nexus.yml. The example beside this file preserves its commissioning version. To reconcile after a publication use the following from a trusted checkout.

```sh
gh workflow run nexus.yml --ref main
gh run list --workflow nexus.yml --limit 3
```

Review failed checks before retrying. If Pages settings change, stop and re-evaluate the legacy gh-pages root guard. Keep scheduled Actions enabled and monitor the latest successful run, especially after extended repository inactivity. Verify the current catalogs before restoring a previous revision. Never restore historical signed feeds from the inventory.
