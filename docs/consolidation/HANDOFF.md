# Handoff da versão consolidada

## Ponto de partida

- **Branch canônica** `integration/complete-ccod`. Checkout `COD-Consolidado`. A pasta que recebe o próximo build de trabalho é `COD-Consolidado/out/build/release`.
- **Build de referência** EXE/DLL de 02/12/2026, compilados na revisão `1449e9c` e com SDK limpo `e0de3e4`. Os commits de documentação posteriores não exigem recompilação. O F1 completo foi confirmado pelo dono na build de QA anterior do #29. Nessa build consolidada, F1, fada, materiais e demais funções devem ser confirmados no binário atual conforme o [Roadmap](ROADMAP.md).
- **Build de teste** `COD-Para-Testar` promovida para `8095895` em 05/12, com a suavização da cena experimental e o antisserrilhado de apresentação. Backup anterior em `Backup/COD-Para-Testar-before-8095895`. Validação visual em jogo pendente.
- **Build habitual** `Castlevania COD Recomp/out/build/release` continua como referência de recuperação. A branch local `main` em `ce712a6` guarda a experiência gráfica de dezembro. `COD-PR29-F1-QA` guarda a prova isolada da restauração do F1. `COD-Jmafort-Reference` permanece referência somente de comparação.

## PRs e dependências

- [#29](https://github.com/Neguchads/ccod-xbox-recomp/pull/29) consolida os históricos legados, restaura o F1 e protege o caminho nativo de saves. Seu destino é `development`. O PR da versão completa fica empilhado sobre `integration/consolidate-20261201`, para revisar as mudanças desta candidata sem duplicar a consolidação.
- [#17](https://github.com/Neguchads/ccod-xbox-recomp/pull/17) está mesclado na linha pública antiga. Os arquivos gráficos foram reaplicados na candidata em `6b118f8`. [#27](https://github.com/Neguchads/ccod-xbox-recomp/pull/27) é antecedente histórico do protótipo gráfico. O runtime novo deve chegar pelo D3D12 local. [#26](https://github.com/Neguchads/ccod-xbox-recomp/pull/26) e [#18](https://github.com/Neguchads/ccod-xbox-recomp/pull/18) já estão na ancestralidade da candidata, com validações em jogo ainda a registrar.
- Commits locais da candidata: `2243fc7` catálogo F1, `6b118f8` cache/PNG/mipmaps, `589e429` manifesto RecompLauncher e `1449e9c` contato da fada. A branch preserva as bases. Conferir o SHA do PR #29 antes de redirecionar o PR empilhado para `development`.

## Evidência e continuidade

- Desempenho por sala (09/12). Em F1 > Diagnóstico, ligue Registrar desempenho no log. O D3D12 lê timestamps da fila no fence já usado pelo frame e registra os tempos GPU antes da composição final e durante a composição. Os resultados indicam estágio, sala, número de amostras e se o intervalo inclui salas diferentes. Em Garibaldi Temple, mapa 2, sala 18, registre 30 s a 1× e 100% de resolução interna, sem abrir F1 ou tirar F3 durante a medição. Compare GPU, espera da CPU, swap e uploads antes de mexer no render.

- Profundidade antes do HUD (09/12). Na captura F3, o renderizador copia a profundidade no mesmo ponto em que já captura a cor da cena. A profundidade precisa corresponder ao último draw 3D daquele alvo e ter a mesma resolução. O log registra o endereço correspondente, e `depth_before_hud.bmp` permite comparar a imagem com `scene_before_hud.bmp`. Referência de arquitetura: `FinishFrame3d` no patch MIT do SDK do jmafort `00408f1`. Validar o par em jogo antes de usá-lo em passes temporais.

- Candidata de sombra e FPS (09/12). Branch `fix/release-shadow-pacing` sobre `665b631`, a revisão da pasta de teste anterior. O D3D12 preserva as operações stencil dos dois passes com winding invertido do Hector. O limitador mantém a fase com quadros no prazo e reinicia a contagem após um atraso. Validar em jogo a 1×, 60 FPS, escala interna 100% e sombra ligada, com caminhada em chão plano, escada e parede. Confirmar com F3 e medir os tempos de quadro antes de publicar.
- Proporção de tela (05/12). F1 > Vídeo e áudio > Gráficos oferece Automática (16:9 ou 4:3), 4:3, 16:9 e 16:10, com resoluções 16:10 (1280x800, 1920x1200, 2560x1600). O jogo recebe a sinalização 4:3/16:9 ao criar o dispositivo; quando a proporção pedida difere, o eixo x da projeção 3D é corrigido. **HUD/menu nativo corrigido para 16:10 via escala horizontal (wanted/boot); 4:3 e 16:9 valem para todos os elementos depois de reiniciar.** Falta QA visual.
- Proporção de tela (05/12). F1 > Vídeo e áudio > Gráficos oferece Automática (16:9 ou 4:3), 4:3, 16:9 e 16:10, com resoluções 16:10 (1280x800, 1920x1200, 2560x1600). O jogo recebe a sinalização 4:3/16:9 ao criar o dispositivo; quando a proporção pedida difere, o eixo x da projeção 3D é corrigido. Em 16:10 a cena já fica correta e o HUD/menu nativo seguem o layout 16:9; 4:3 e 16:9 valem para todos os elementos depois de reiniciar. Falta QA visual.
- Proporção de tela (05/12). F1 > Vídeo e áudio > Gráficos oferece Automática (16:9 ou 4:3), 4:3, 16:9 e 16:10, com resoluções 16:10 (1280x800, 1920x1200, 2560x1600). O jogo recebe a sinalização 4:3/16:9 ao criar o dispositivo; quando a proporção pedida difere, o eixo x da projeção 3D é corrigido. Em 16:10 a cena já fica correta e o HUD/menu nativo seguem o layout 16:9; 4:3 e 16:9 valem para todos os elementos depois de reiniciar. Falta QA visual.
- Cena antes do HUD (05/12). O D3D12 usa as chamadas já identificadas de sprites e textos do HUD nativo para copiar a cor da cena para outra textura. Exige desenho anterior de geometria com escrita em profundidade no mesmo alvo e quadro. F3 grava `scene_before_hud.bmp` quando encontra o limite e aponta draws com profundidade posteriores ao HUD. O filtro opt-in Suavização da cena (experimental) atua nesse limite. Compare F3 jogando e no menu antes de reutilizar a textura para histórico temporal.


- Camera e mouse (05/12). F1 > Controles > Teclado e mouse: qualquer botao do mouse (esquerdo, direito, central, laterais) mapeavel; roda do mouse aproxima/afasta a camera em TODOS os modos (incluindo original) com velocidade configuravel ("Velocidade do zoom"); sensibilidade do mouse melhorada na camera padrao (modo 0); cursor escondido automaticamente quando o jogo tem foco e o menu esta fechado (ShowCursor FALSE/TRUE). Camera orbital removida (era modo 5); modos agora 0-4. Falta QA visual.
- Inversao roda do mouse (05/12). F1 > Camera e F1 > Controles > Teclado e mouse: opcao "Inverter roda do mouse (zoom)" para inverter a direcao do zoom da roda do mouse. Sensibilidade do mouse aumentada para ate 0.2 (era 0.05).
- Auto-hide cursor corrigido (05/12): cursor APARECE ao abrir F1 (menu) e ESCONDE ao fechar menu/voltar ao gameplay. Corrigido contador ShowCursor balanceado (loop ate contador >=0 ou <0). Falta QA visual.
- Upscaling espacial (FSR 1) removido: implementacao causava zoom indesejado na tela. Opcoes de antisserrilhado agora: Desligado, Suavizacao espacial, Supersampling, Suavizacao da cena (experimental).
- Upscaling espacial (FSR 1) removido: implementacao causava zoom indesejado na tela. Opcoes de antisserrilhado agora: Desligado, Suavizacao espacial, Supersampling, Suavizacao da cena (experimental).
- Antisserrilhado de apresentação (04/12). O F1 oferece Desligado, Suavização espacial, Supersampling e Suavização da cena (experimental). A suavização usa o quadro nativo composto. Supersampling resolve a imagem com múltiplas amostras quando a resolução interna supera a saída. O F1 e o minimapa são desenhados depois do filtro. As duas capturas locais de QA mostram que o marcador de back buffer não identifica o destino dos draws desse caminho. F3 agora registra o destino efetivamente apresentado para cruzar com o log dos draws.

- Campo de visão nativo e captura (04/12). F1 > Vídeo e áudio > Gráficos oferece FOV de jogo 100–200% no executável Xbox USA identificado. A opção usa o setter de projeção e fica restrita à câmera de jogo, com guarda para cenas e menu nativo. Comparar 100% e 150% na mesma sala, depois abrir mapa e menu e testar uma cutscene. F3 registra sinais por draw para localizar a composição nativa do HUD, incluindo destino, modo dos vértices e leitura de render target. Comparar capturas de área aberta, HUD, menu e efeitos antes de inserir uma passagem temporal.

- Base de QA em 04/12. `b0233d4` no [PR #32](https://github.com/Neguchads/ccod-xbox-recomp/pull/32) reuniu o zoom do minimapa, diálogos e cabeçalhos PC e o filtro de nitidez de apresentação. A primeira fatia seguinte torna a intensidade persistente no F1. A sequência completa e os critérios estão no [roadmap](ROADMAP.md). A próxima dependência para TAA/FSR/DLSS é separar a cena do HUD nativo na entrada D3D12.

- Save/load e apresentação (04/12). Os textos de armazenamento usam termos de PC. O atlas nativo conhecido troca os dois cabeçalhos por PC na GPU. Em F1 > Vídeo e áudio > Gráficos > Shader de apresentação, Nitidez filtra o quadro do jogo antes do F1. Para QA, conferir os cabeçalhos de save e load, espaço vazio, salvamento bem-sucedido e comparar Original/Nitidez na mesma cena.

- Paridade de menu (04/12). O [inventário](../MENU-PARITY.md) cruza as duas referências. A primeira fatia adiciona mouse central e laterais, limpeza de atalhos, zona morta, inversão vertical e pausa sem foco. Conferir em jogo a persistência dos mapeamentos e o retorno do foco.

- Alcance e neblina (04/12). F1 > Vídeo e áudio > Gráficos tem presets independentes 1×/1,5×/2×/4× e opção de neblina desligada, com 1× padrão. A implementação local usa as rotinas nativas verificadas do Xbox USA. Testar área aberta, sala interna, cutscene e reset. A compensação de céu/backdrop do jmafort continua pendente de comparação visual.

- Sombra (04/12). O F3 224048 registrou os dois draws stencil de Hector. A grade do patch MIT do jmafort foi adaptada ao backend ativo, com modos exatos e descrição do alvo linear. Os testes de grade e stencil WARP passaram e o build Release linkou. A nova captura registra grade, modo e execução do volume. Falta comparar a posição da sombra na mesma cena.

- Build Release e ligação EXE/DLL passaram. CTest Windows 9/9 e suíte local com 101 testes Python (3 pulados) mais C++ passaram. Dez assinaturas da fada conferidas no XBE local. O fixture sintético de Mortvia no fork passou. O manifesto passou contra o esquema oficial fixado e o teste sintético de ZIP. Nenhum resultado de GPU ou save de campanha é inferido desses testes.
- Para reproduzir, preparar um SDK limpo em `e0de3e4`, o XBE USA fornecido localmente e o `config/game.toml` validado para o mesmo XBE. O gerador automático não encontrou a paleta nesse caso. Confirmar que o header gerado contém `HAS_D3DDevice_SetPalette 1`. Compilar Release, rodar `tools/test-local.cmd` e CTest em `tools/ci`. Usar o fluxo build em CI para suprimir a abertura automática.
- Próxima fatia gráfica: capturar as cenas da issue #4 e comparar a sombra de Hector, sem ativar efeitos avançados. Em paralelo ao diagnóstico, delimitar a passagem de composição para separar cena e HUD. O ponto de entrada compilado é `src/common/d3d12_diagnostics.cpp`, que inclui `d3d12_runtime.inc`. O `Present` externo do SDK não é a passagem executada por esta build.
- Próxima fatia do menu: inventário de mapeamentos/atalhos e perfis do Xbox contra o CDOS antes de alterar a hierarquia. O layout atual, em `src/common/menu_layout.h`, tem 22 páginas. A busca e o catálogo PT-BR/EN devem acompanhar as opções adicionadas.
- Não inserir ROM/XBE, saves, configurações pessoais, binários ou logs locais nos commits. Usar saves descartáveis em QA e manter hashes da instalação habitual. Somente o dono abre o jogo. Cada avanço atualiza o estado e a evidência por etapa no [Roadmap](ROADMAP.md).

---

## Histórico da consolidação inicial

# Consolidation handoff

Date: 2026-12-01. No feature expansion. Review candidate only.

## Recovery and ancestry

- main before integration: `77312ca303c287577ad197c3c9023555092cfdff` — archive/pre-consolidation-main-20261201.
- development before integration: `0f4ec4e42d077412f8147f994b1bc21f1d268804` — archive/pre-consolidation-development-20261201.
- Integration: integration/consolidate-20261201. Merge commit uses development as first parent and main as second parent; no rebase or force push. The tree starts with main and selectively retains the development homepage and safer QA scope.
- See [branch audit](BRANCH_AUDIT.md) and [roadmap](ROADMAP.md).

## Conflict resolution and concrete defects

1. Restore the complete pre-redesign development F1 menu because main replaced multiple pages, including Saves and session and character selection, with stubs. Keep main's new menu and rendering source files in the tree/history for subsequent review, without advertising them as functional. No new renderer capabilities added.
2. Keep the main shared request/status implementation in stage_select.cpp, use a compatible extern header, restore the native-only stage rules, test and native consumer section from development, and preserve other main hooks. Main's extended list was not validated against actual room/spawn data; its array contained default-filled entries and its test both accepted extended index 11 and rejected packed value 12. Do not accept fabricated destinations.
3. Quick Save currently serializes settings, not native campaign state. Remove F5/F12 activation, force auto-save off when reading/writing settings, disable automatic save/load entrypoints, and correct ReadStageRoom to check two bytes before reading the byte-sized stage and room. Do not remove existing files or claim that game saves are restored.
4. Keep main's rendering/PC prompt changes and all other source as review candidates; DXR contains a placeholder instead of demonstrated DispatchRays, and the old menu Apply button only set a local status flag. Do not describe these as production capabilities.
5. Add the existing Stage Select rule test to source-only CI and undefine NDEBUG for standalone Release tests, so assert-based tests are not silently disabled. Extend CI and CodeQL branch coverage without changing release publication.
6. Preserve new English landing page, separate PT-BR guide, original vector artwork and evidence dashboard. Correct experimental feature descriptions; no fake progress or screenshot.

## Evidence

On the supplied local source snapshot with the earlier native-only patch applied: Clang and GCC C++20 with -Wall -Wextra -Werror -DNDEBUG -UNDEBUG passed Stage Select, damage rules and capture path (six executions). Five Python menu tests passed on the supplied snapshot. Git blob checks after LF normalization matched main's area_names.h, damage and capture tests and respective headers; native-only stage rules and test matched development. These exact source-level checks do not establish integration build or gameplay correctness. The Python snapshot was not proven equivalent to the candidate. The sandbox cannot resolve github.com for a full clone and has no Windows SDK or legal local game assets for a complete runtime build. Gitleaks was not installed. No full candidate CI result was available before opening the PR.

## Merge boundary

Do not promote to main or release. Do not merge this integration into development until candidate CI and technical review pass, including local Windows linkage (new menu/runtime source interactions), stage transition and save isolation. Keep old branches until semantic equivalence/ownership is verified. No game data, generated code, proprietary binary, save or private local note was added.

## CI follow-up — 2026-12-01

For integration commit `0cd34004f0ad2c4620643a3b7d1aa85e6596ce14`, GitHub Actions completed Python helpers (#73), advanced quality (#61), workflow security/zizmor (#49), and source-only regression (#65, both Linux and Windows including public hygiene and packaging) successfully. CodeQL (#61) failed for both languages at Analyze source because init used v4.39.4 and analyze used v4.39.5. Both actions are now pinned to the same verified upstream v4.39.5 commit `915412ff23e8b7659517e607487dbeae018f2934`; Dependabot groups CodeQL action updates. The previous results apply only to the previous commit. New CI must run.

The pinned XboxXBERecomp SDK's `runtime/app/app.h` does not declare `app::g_render_frame_hook`. Remove the incompatible automatic pipeline registration and unused output accessor, and exclude the unfinished renderer and replacement menu translation units from the host build while preserving their sources and history. The original renderer and full F1 menu remain the integration path. Quick Save's runtime self-test assumed no guest image and empty live slots but ran with a loaded image, potentially writing files; remove the unsafe self-test and unlinked standalone executable from the local runner. Remove per-frame prototype tracking/auto-save call. Do not claim Quick Save support or a fully built executable. The isolated settings prototype remains in source, not a campaign save.

Exact blob comparisons against archived main: automation/security-ci-licenses has identical Dependabot, LICENSE and LICENSE_SCOPE blobs, but workflow-security differs. The old chore/CI Dependabot and CI files, supply-chain branch workflow, and Windows regression branch workflow differ from main. Retain these branches for semantic review; no deletions. Full Windows build, runtime testing and new checks are still required.

## Verified Actions and legacy inventory follow-up

All five workflows completed successfully on reviewed snapshot `5704e4551d10c8c258dafe7c97e3f4ba22c92ee6`: [Python helpers](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/46771077444), [zizmor](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/46771077469), [advanced quality](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/46771078106), [regression](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/46771077449) and [CodeQL](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/46771077663). Linux and Windows standalone regressions, public hygiene and packaging passed. Python and C++ CodeQL jobs uploaded SARIF results successfully. Job logs do not establish an empty alert inventory; review Security > Code scanning alerts and dependency alerts separately. The advanced-quality workflow ran Python quality; docs/node jobs were skipped. These results are tied to the snapshot above, not the subsequent documentation/CI commit.

Complete exact changed-path comparison of all legacy refs is recorded in BRANCH_AUDIT.md (99 branch/path records: 42 identical, 48 different, nine absent). Do not delete any branch or treat differing hashes as proof of missing functionality. Verified donor license boundary from the exact upstream README revision. Restore /tools Dependabot coverage and advanced-quality pushes to development; no release behavior changed.

## Local Windows approval procedure

See [NATIVE_VALIDATION.md](NATIVE_VALIDATION.md). Only the owner runs the legal local game. Do not automatically launch or overwrite existing saves. Full runtime build, hook binding, save isolation, gameplay and independent release review are outstanding. The PR is mergeable mechanically, but remains Draft and unapproved by policy. No successful full native build is claimed. Main and development remain unchanged.

## Security review follow-up

Reviewed integration snapshot `4459ac3f79f4b7859f21c2263b59f3367f1f8783`: [zizmor](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/46772215209), [CodeQL](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/46772215170), [advanced quality](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/46772215896), [Python helpers](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/46772215354), and [Linux/Windows standalone regression](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/46772215411) all completed successfully. However, the PR security review contains unresolved [zizmor alert #8](https://github.com/Neguchads/ccod-xbox-recomp/security/code-scanning/8) for insufficient Dependabot cooldown. Set `cooldown.default-days: 7` for all three update scopes (root pip, tools pip and GitHub Actions) without modifying existing pins or groups. GitHub documents that cooldown applies to version updates, not security updates: https://docs.github.com/en/code-security/reference/supply-chain-security/dependabot-options-reference#cooldown. Recheck the alert and new exact-head CI before resolution. The connector rejected direct Code Scanning and Dependabot alert inventory requests; full alert review still requires access through the repository Security tab. No review was dismissed or marked resolved.

Stable release planning is now tracked independently in [PR #30](https://github.com/Neguchads/ccod-xbox-recomp/pull/30), targeting development. It contains the seven-gate roadmap, 26 native QA cases and handoff in English. Do not merge PR #29 without full native validation; no feature expansion.

## Distribution and documentation follow-up

All five workflows passed on `8366a2062ca339da5bd0b55c6e195d6ee1008a75`; the Dependabot cooldown review thread is resolved in GitHub. Full repository alert inventory remains inaccessible through this connection. PR #30 documentation-only checks also passed (four executed workflows), but independent review remains pending. No merge or release.

Issue #22: the existing release kit carried the GitHub homepage without its linked artwork, language guides and other repository documents, and did not explicitly include LICENSE or LICENSE_SCOPE.md. Keep the generated bilingual offline README.txt and existing player/mod/localization guides, include both root legal notices, and link source-build instructions to the online repository. Do not package the GitHub-only homepage or relax proprietary-file exclusions. Add a synthetic complete-kit regression (mocked VC runtime and SDK notices, no actual game data), checking notices, allowed contents, CRC and digest. The old local documentation test required every Markdown file to use the same bilingual layout and prohibited separate PT-BR files; reconcile it with the agreed homepage/language split while retaining link validation and bilingual checks for existing guides. Correct both relative launcher-manifest links in the feature audit and include doc-link tests in source-only CI. New commit results pending; no actual Windows release archive generated. Final launcher metadata remains blocked on verified release bytes.
