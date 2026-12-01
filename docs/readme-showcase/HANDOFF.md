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
