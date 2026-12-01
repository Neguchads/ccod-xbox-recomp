# Consolidation roadmap

- [x] Inventory all original branches and compare ancestry/changed paths.
- [x] Preserve exact main and development recovery refs.
- [x] Create a two-parent integration candidate without rewriting either branch.
- [x] Restore full F1 interface and native-only Stage Select; block misleading Quick Save activation.
- [x] Reconcile English homepage and language guides with actual experimental status.
- [x] Add existing Stage Select test to source-only CI and keep Release assertions active; extend development CI coverage.
- [x] Execute targeted Clang/GCC tests and compare relevant source blob hashes; record snapshot Python test limits.
- [ ] Obtain successful PR CI: Linux/Windows source regression, Python helpers, advanced quality, CodeQL, workflow security, packaging/public hygiene; review findings.
- [ ] Build full Windows recomp with original SDK and user's legal game copy; confirm hook registration, F1 pages, input, graphics, normal saves and native transition with disposable saves.
- [ ] Review Quick Save prototype and graphics pipeline only for consolidation/defects; no new feature work.
- [ ] Complete exact file comparisons and license/provenance review for remaining legacy branches; archive or delete only proven redundant branches after review.
- [ ] Merge reviewed integration into development preserving both histories. Re-run checks on resulting head.
- [ ] Promote development to main only with release evidence, independent review where required, and confirmed distribution rights; preserve both permanent branches.

No force push, branch deletion or release publication in this candidate. The scope is stabilization, not expansion.
