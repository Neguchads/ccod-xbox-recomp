# Graphics — scene sharpening and full-frame presentation

- **Reference:** JMAFort `00408f1`, graphics menu semantics and D3D12 temporal-AA placement.
- **Candidate:** `fix/render-pr39-on-development`, based on current development `5beeb84`. The original PR #39 branch remains preserved while its base reports conflicts.
- **Active entry:** `src/common/d3d12_diagnostics.cpp` includes `src/common/d3d12_runtime.inc`.
- **Status:** full Windows Release build and local automated tests passed; visual gameplay check remains pending.

## Behavior and scope

The active D3D12 backend already identifies the native HUD boundary and can smooth the copied scene before the HUD is drawn. The experimental presentation mode also crops the final blit UVs to 66%, which magnifies the presented image. The existing sharpening option currently runs on the final composed frame, including the HUD.

Adapt the JMAFort behavior to this backend: smooth and sharpen only the 3D scene at the pre-HUD boundary, leave the HUD at native output sharpness, and present the entire frame without a crop. Preserve the existing settings keys and behavior of the other AA modes. This does not add or claim temporal AA, FSR, DLSS, or frame generation.

## Acceptance criteria

| ID | Scenario and preconditions | Expected result | Verification |
| --- | --- | --- | --- |
| A1 | Select experimental scene smoothing and/or the sharpening presentation option. | The active D3D12 path requests the pre-HUD scene pass; sharpening is clamped to 0–100% and applied after scene smoothing in a separate pass when both are enabled. | `test_presentation_math` covers scene-pass selection, normalized strength and pass separation. `test_shader_disk_cache` compiles the active blit HLSL and checks the C++/HLSL constant offsets on Windows. |
| A2 | Present any AA mode, including experimental scene smoothing. | The final source rectangle uses the complete frame; no experimental-mode UV crop is applied. | `test_presentation_math` checks the presentation plan and the release build compiles the runtime. |
| A3 | Run automated checks on the rebased candidate. | Full Windows Release target and local automated suite pass without weakening existing assertions. | Full target linked; `tools/test-local.cmd` passed (101 Python tests, 3 known skips, plus C++/WARP cases), CTest 11/11 and selected Python checks 30/30. |
| A4 | In game, compare the same scene with sharpening off/on and experimental smoothing off/on. | 3D detail changes, HUD edges/text remain unchanged, and the image framing does not zoom. | Owner's visual gameplay check; pending until the owner launches QA build. |

## Implementation notes

The reference's menu sends sharpness to the temporal-AA frame, keeping it part of 3D reconstruction. This candidate has a custom spatial pre-HUD pass rather than that temporal pipeline, so the setting is wired into the existing scene copy and shader. If smoothing and sharpening are both enabled, the result is copied to a scratch texture between passes so sharpening samples the already-smoothed image. No JMAFort implementation source is copied.

## Result and continuity

The scene-only shader pass, full-frame presentation, menu strings and regression coverage are implemented. When smoothing and sharpening are combined, a scratch copy separates the two passes so the sharpener reads the smoothed image. The active HLSL is compiled and its C++/HLSL constant-buffer offsets are reflected by the Windows shader test. The full Windows Release target and local suite passed on the rebased candidate. The original PR's 2026-12-09 checks used a different base; current rebase evidence is in `logs/verification/2026-12-21-pr39-rebase/verification.md`. Keep gameplay evidence separate from compilation and automated tests.
