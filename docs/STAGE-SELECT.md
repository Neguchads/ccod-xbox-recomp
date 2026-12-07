# Native Stage Select — experimental

English · [Português (Brasil)](#pt-br)

## Scope

Open F1 (or L3+R3) > Gameplay > Saves and session > Stage Select. Acknowledge the disposable-save warning, choose an original teleporter destination, and select Load stage. The menu closes and the next eligible native gameplay poll receives a one-shot request. No save files are imported, generated, edited or distributed by this feature. The game itself may change progression or write saves; use an isolated copy of the game and disposable save data. No claim of safe use on a personal save.

## Static evidence from the supplied local USA XBE recompilation

| Address | Role |
|---|---|
| `0x4E91F0` | Eleven 6-byte teleporter records; loop `0x889D0` ends at text-field pointer `0x4E9236`. First three bytes are passed as destination arguments by `0x88C10`; byte 3 is a separate flags byte and bytes 4–5 are a text ID. |
| `0x2F6950` | Native pending destination setter; arguments are stage, room and entry parameter (exact entry semantics remain unverified). |
| `0x2F6AD0` | Native transition request setter; request type 6 appears in original transition paths. |
| `0x2F6B00` | Native request consumer; hook restricted to return address `0x57467` in active-gameplay dispatcher `0x57440`. |
| `0x2F62E0` | Native flag setter; generic transition path at `0x888D2` sets `0x100000A4` to 1. |
| `0x2F6990` | Native location commit in room-loading FSM (call at `0x570F3`). Never called directly by the feature. |

Reference: local generated partitions 10, 16 and 91. Generated code and game assets are intentionally not included. The executable-byte signatures were reconstructed from decoded instructions and must be confirmed against the mapped image at runtime; mismatch fails closed. The generic transition sequence is a candidate, not a proven drop-in replacement for the original teleporter actor/cinematic; the special `0x4000400D` flag and cinematic steps are not replayed.

## Safety and limitations

- Opt-in per process, one-shot, five-second expiry, source map/room check; no override of a native pending transition. Requests are handled on the guest gameplay thread only, not in ImGui's render callback.
- Guard active player, HP, native menu, relevant gameplay flags, known caller, readable and writable mapped memory. These are partial guards, not a complete cutscene/boss/quest-state detector.
- Only known area IDs from the original teleporter table. Boss Rush excluded because it needs its dedicated mode. Unmapped areas, towers, non-teleporter rooms, story progression and boss replay are not supported yet. Stage name alone is not proof of a valid gameplay destination.
- The UI reports submission, not arrival; verify stage/room in the existing diagnostics and verify movement, camera, collisions, enemy spawn and normal doors. If loading fails, stop and restart using disposable test data.
- No generated files, saves or proprietary binaries are distributed. No promotion to main or release until local build and real gameplay pass. The consolidation candidate restores the native-only catalog and previous F1 interface; extended room IDs are not verified.

## Handoff and roadmap

1. Apply on `development` or a local integration branch based on it. Review the diff. Run `tools\test-local.cmd`, then `compile-local.cmd` using the existing SDK and assets; regenerate/relink the local game code as required by the SDK's hook discovery. Verify the new hook is bound, not merely compiled.
2. From a disposable Hector save in ordinary gameplay, test one nearby original destination, then another region. Record expected/actual stage and room, transition completion, movement, collisions, camera, enemies and whether a normal door works. Do not save.
3. Repeat with no opt-in, native menu, pending transition, stale request, and an unrecognized image. Check logs for rejection; normal gameplay must remain unchanged. Verify no change to the personal save folder using hashes before/after tests on a separate copy.
4. Only after real evidence, expand to other modes, unknown map IDs, rooms or boss replay. Update feature audit and preserve the existing graphics roadmap.

Evidence at handoff: pure C++ rules passed under Clang and GCC; menu translation and generated search-index Python suites passed (5 tests). Windows/SDK compilation, hook registration, image signatures, original destination data, gameplay, saves and full regression suite remain unverified in this environment. The supplied local archive had no Git metadata or SDK/assets. Patch contexts were checked against the remote base `b79768a1168b86977d65486dd756b5b36b1634fd`. The same rule and menu tests were rerun against the supplied snapshot. See [handoff](stage-select/HANDOFF.md) and [roadmap](stage-select/ROADMAP.md).

<a id="pt-br"></a>

# Seleção nativa de fases — experimental

[English](#native-stage-select--experimental) · Português (Brasil)

Abra F1 > Jogabilidade > Saves e sessão. Use uma cópia isolada do jogo e um save descartável. Confirme o aviso, escolha um destino da tabela original de teleportes e selecione Carregar fase. A interface solicita a transição ao motor; não modifica diretamente o mapa atual nem gera arquivos de save. O jogo ainda pode alterar o progresso ou gravar saves por conta própria. Não salve a partida de teste.

A análise estática encontrou a rotina original de destino `0x2F6950`, a solicitação `0x2F6AD0`, o consumidor `0x2F6B00` e o commit de localização `0x2F6990`. A implementação é experimental, restrita a destinos conhecidos e ao ponto de chamada do gameplay. Boss Rush, mapas sem identificação, torres, salas arbitrárias e chefes não foram habilitados. O teste unitário das regras e as verificações do menu passaram; build Windows, vinculação do hook, compatibilidade da imagem e gameplay ainda precisam ser comprovados. Siga o roadmap em inglês acima; não faça merge nem publique release antes da validação.
