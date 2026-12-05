# Native Windows approval procedure

This is a release gate, not an automated launch script. Use a new checkout/worktree and a disposable play folder. Never commit or publish original Xbox data, generated code, saves or private logs.

## 1. Exact candidate

From a clean existing clone, fetch the PR head and create a separate worktree (choose an unused directory):

```powershell
git fetch origin integration/ccod-final-preview
git worktree add --detach ../ccod-consolidation-test origin/integration/ccod-final-preview
Set-Location ../ccod-consolidation-test
git rev-parse HEAD
git status --short
```

Provide your own legally obtained USA Xbox default.xbe and game directories in the ignored assets/ directory of this worktree; do not copy the personal hdd or settings. Verify the pinned SDK revision e0de3e44d10443c1c9aad512f36baf133cdd4a60; any local SDK override must match the reviewed interfaces. Open a Visual Studio developer PowerShell with clang++, CMake, Ninja and gitleaks available.

## 2. Build and source gates

Use the existing build and verification scripts. CI is set only for this build invocation to suppress automatic play and interactive install prompts. Restore the environment afterwards. Abort on any non-zero exit.

```powershell
$previousCI = $env:CI
try {
    $env:CI = 'true'
    cmd /c build.bat
    if ($LASTEXITCODE -ne 0) { throw 'Native build failed' }
} finally {
    $env:CI = $previousCI
}
cmd /c tools\verify.cmd
if ($LASTEXITCODE -ne 0) { throw 'Verification failed' }
```

Record the exact checked-out candidate SHA (must match the PR under review), SDK SHA, compiler version, build exit code, test results and redacted secret-scan outcome. Verify the generated hook binding and code DLL linkage; a source-only build does not establish them. Do not publish the generated binaries, private paths or game-derived content.

## 3. Runtime checks (owner-operated only)

- Use a disposable, isolated local save environment. Record the SHA-256 of existing personal C2Save.dat before and after testing without touching the personal play folder. Do not share saves or raw private logs.
- Open the game manually. Verify title screen, loading, normal movement, controller/keyboard, F1 pages, native camera/HUD/minimap, normal doors, audio and ordinary game saves in the disposable folder.
- Verify Stage Select remains opt-in. In ordinary gameplay try one original nearby teleporter and one other region; confirm requested and actual stage/room, control, collision, camera, enemies and a subsequent normal door. Test rejection without opt-in, incompatible image, menu/pending transition and stale request where reproducible.
- Verify F5/F12 and automatic Quick Save do not write preference snapshots or replace campaign saves. Confirm the experimental menu/renderer prototypes are not activated in the stable path.
- Run existing COD_DEV_SELFTEST procedure in the isolated test environment if applicable, inspect actual outcomes and use tools/verify-dev-runtime.ps1 only with matching freshly produced logs. Do not treat an old report as current evidence.

## 4. Approval record

| Gate | Evidence required | Status |
| --- | --- | --- |
| Current PR head CI | Five workflows completed on exact head, findings reviewed | Pending |
| Native Windows build | Successful build and verify.cmd, exact SHA | Pending |
| Guest hooks and gameplay | Owner-observed behavior and redacted relevant evidence | Pending |
| Save isolation | Personal save hashes unchanged, disposable test folder | Pending |
| Provenance/security | Review relevant alerts and licensing, no proprietary artifacts published | Pending |

A PR merge into development must preserve both histories with a merge commit, after gates are satisfied. Promotion to main and release require separate approval. No force push, squash of the integration merge, or deletion of legacy work.
