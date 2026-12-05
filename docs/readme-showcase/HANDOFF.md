# README showcase — handoff

Date: 2026-12-01. Documentation-only feature branch based on development `9310970e702c6db98b5b4ed357aacdbb4c135953`.

## Scope

Use the CDOS Nintendo DS recomp landing page as a structural reference: hero, badges, concise feature table, install flow, evidence dashboard, community links, documentation and legal notice. Preserve the existing full bilingual guides in separate files. Artwork is original SVG and not a game capture. No runtime code or license file changed.

## Evidence and decisions

- Source: CCOD README, GUIDE, FEATURE_STATUS, LICENSE_SCOPE and RecompLauncher manifest on development.
- Dashboard: eight registered audit items at baseline 3578409 (2 gameplay documented, 1 automated evidence, 1 ready, 4 open). This is a scoped historical snapshot, not implementation coverage or full-campaign verification.
- Launcher manifest contains placeholder hash and size, so the badge links to the listing without implying verified distribution.
- The old README's undecided-license sentence conflicts with LICENSE and LICENSE_SCOPE. The guides now describe the actual proposed MIT scope without expanding it.
- PR #26 is development-only/experimental; do not advertise it as stable.
- Preserve old README section anchor destinations by routing readers to the appropriate installation or documentation section. Full original text (apart from navigation, license correction and absolute release links) remains in the language guides.
- No screenshots were published. Obtain authorized real captures before adding them.
- Main and development diverge; do not promote unrelated runtime changes via this docs PR.

## Review gates

Verify GitHub-rendered SVG artwork in light/dark themes and mobile, badge destinations, all guide links and language navigation. Recount the dashboard when the audit changes; update the source baseline and both theme assets together. Review CI results before integration. No build or gameplay test claimed for this documentation-only work.

## Portfolio alignment — 2026-12-05

Reference inventory: CDOS NDS (hero, split language navigation, theme-aware status and subsystem cards), CAOS GBA (same visual family, development-first evidence, roadmap), CSOTN Saturn (honest developer-preview setup and device limitations), Chad Standard Recomp (English-first engineering navigation), RecompLauncher SDK (verified distribution metadata boundary), and saturn-recomp (technical reference, not a game landing page). Only CCOD is modified. The original vector fortress hero and language badge are retained. New locally authored SVG quick-navigation cards and subsystem cards use the semantic light/dark colors in .github/design-system.json; icon artwork is original simple line geometry, not imported library files. Status is still the existing eight-item historical audit, not new gameplay evidence. The dashboard uses no invented completion percentages. All navigation has accessible text alternatives and an ordinary Markdown equivalent. No screenshots exist in the verified development tree; do not represent the artwork as gameplay.

Implementation base: development `a2387b34d8829ac3b85707c58b0ad063c387c6f1`. PR #29 and stacked PR #32 also edit README.md; preserve their reviewed technical changes and the visual layout during reconciliation. PR #30 is closed and unmerged; its proposal remains available as historical planning, not an adopted release. Do not merge any runtime candidate solely for homepage publication. Main remains unchanged until the owner-approved promotion path. Only docs and SVG assets changed. GitHub rendering on mobile and both themes and CI are pending.
