# Branch lifecycle

## Permanent branches

The repository keeps exactly three permanent branches:

- `main`: public, release-ready source.
- `development`: reviewed integration and default PR target.
- `tests`: synchronized validation baseline, kept at the same source tree as `development` after an integration change. Its commit id may differ because permanent refs move through PRs.

Short-lived `fix/`, `docs/`, `ci/`, `refactor/`, `security/`, `perf/` and necessary `integration/` branches exist only while work is under review. Dependabot branches are temporary. A merged task branch is deleted only after its work is present in a permanent branch, no open PR depends on it, and its exact remote head has been checked.

## Promotion and synchronization

1. Open scoped PRs into `development`; require passing exact-head CI and review appropriate to the change.
2. Merge reviewed work into `development`.
3. Open a PR from the accepted `development` snapshot to `tests`; after checks pass, verify `git diff origin/development origin/tests` is empty. Their commit ids may differ.
4. Promote `development` to `main` through a reviewed PR after release checks. Do not update permanent branches by force push.
5. Keep local tracking branches aligned with `origin/main`, `origin/development`, and `origin/tests`. Preserve worktrees with uncommitted changes; do not switch, reset, or remove them during sync.

## Cleanup safeguards

Before removing any old remote or local branch, compare its exact tip and unique commits with all three permanent branches, inspect its open PRs and worktrees, and confirm its content is represented elsewhere. Preserve a backup ref when exclusive work cannot be proven integrated. The repository owner controls remote deletion and branch protection. The inventory script is read-only and cannot authorize deletion.

## Current synchronization work — 2026-12-21

- PRs #40, #41 and #42 are merged. CodeQL v4.39.7, setup-python v7.1.0 and CodeQL branch filters are synchronized across the three permanent branches.
- PR #43 merged as the clean docs/governance replacement for #38. PR #38 is closed and its `docs/home` branch is deleted after its four unique content commits were reapplied. PR #44 synced `tests` to the same source tree as `development`.
- PR #39 was retargeted to `development` and is conflicting because it includes old integration history. Its five rendering code/spec commits were reapplied on `fix/render-pr39-on-development`; exact-head review and CI are pending. The original PR head and local graphics worktree remain preserved.
- Exact remote cleanup is pending. Historical branches must not be deleted solely to meet the three-branch target until their exclusive commits and worktree ownership are accounted for.

## Validation

Run `python tools/branch_governance.py .github/branch-governance.json` and `python -m unittest -v tools.test_branch_governance`. The report is advisory: it cannot establish code equivalence or delete refs. CI/security push triggers for `main`, `development` and `tests` must stay aligned.
