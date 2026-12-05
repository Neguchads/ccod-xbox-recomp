# Roadmap da versão consolidada

## Base e fluxo Git

A branch de trabalho canônica é `integration/complete-ccod`, no checkout `COD-Consolidado`. A build de desenvolvimento é `out/build/release` desse checkout. A primeira build de referência foi compilada em `1449e9c` com XboxXBERecomp `e0de3e4` e o F1 completo do PR #29. A build de jogar existente continua identificada separadamente até a promoção da candidata. O [handoff](HANDOFF.md) registra como distinguir os binários.

O [PR #29](https://github.com/Neguchads/ccod-xbox-recomp/pull/29) entrega a base de consolidação a `development`, preservando as duas histórias. O trabalho da versão completa fica em um PR em rascunho sobre a branch do #29. Após a integração do #29, conferir a ancestralidade e redirecionar o rascunho para `development`. Promover a `main` após os critérios de release. Preservar as referências dos experimentos e evitar novas branches permanentes para o mesmo runtime.

## Referências auditadas

- Xbox consolidado em `1449e9c`, com F1 de seis abas, busca, menus PT-BR/EN e testes locais. [Auditoria](../FEATURE_STATUS.md)
- jmafort em `00408f145232c2593fef47499979adac5024ba98`. Levar mudanças pelo D3D12 efetivo do CCOD. O patch do SDK tem licença MIT declarada. Conferir arquivo por arquivo ao adaptar código de jogo, bibliotecas de GPU e exemplos. [Plano gráfico existente](../GRAPHICS-UPSTREAM.md)
- CDOS em `d771d43f4dfeab401b91ad5b697795b2cbbe363f`. Referência de opções e hierarquia, com implementação e layout próprios do Xbox. [Guia e opções do CDOS](https://github.com/Neguchads/cdos-nintendods-recomp/blob/d771d43f4dfeab401b91ad5b697795b2cbbe363f/README.en.md)

## Entregas e critérios

### Sequência de paridade gráfica com jmafort

| Fase | Entrega e condição de aceite |
| --- | --- |
| 1. Apresentação | Nitidez regulável, escala interna 50–200%, filtro anisotrópico até 16× e pack HD. Conferir persistência, restauração e captura com opções ligadas e desligadas. 4:3, 16:9 e 16:10 estão no F1, com resoluções 16:10 e correção do eixo x da projeção. **Horizontal HUD correction is present for selected paths; full 16:10 native HUD/menu acceptance remains pending.** 4:3/16:9 completos exigem reiniciar. Falta QA visual. |
| 2. Cena e interface | Cópia de cor antes do HUD nativo e filtro espacial experimental já implementados para o caminho identificado. Validar a ordem dos draws, separar profundidade e compor o HUD nativo na resolução de saída. Provar transições, resize, pausa e captura. |
| 3. Reconstrução temporal | Suavização espacial e resolve de supersampling disponíveis na apresentação. A etapa 2 prepara TAA próprio e modalidades AMD FSR/NVIDIA DLSS. Native, Quality, Balanced e Performance, com jitter, vetores de movimento, reset de histórico e ajuste de nitidez do FSR/TAA. Provar fallback em cada backend. |
| 4. Alcance, materiais e vídeos | FOV de jogo 100–200%, alcance e neblina independentes e Far View 4× disponíveis, com QA em aberto. Confirmar o enquadramento de cutscenes. Portar o comportamento de relevo desligado/baixo/alto, preservar materiais e HUD. Integrar vídeos HD locais com Fit, Fill e Original, comparando áudio e timing. |
| 5. HDR e geração de quadros | HDR com pico e brilho da cena, fallback SDR, FSR 3 FG e DLSS FG com detecção de suporte. Conferir latência, FPS interno/saída, troca de monitor, pausa e VSync. |
| 6. AO e ray tracing | AO desligada/baixa/alta e DXR opcional para AO ou iluminação indireta. Intensidade de 0 a 200%, fallback sem DXR e sombra original de Hector preservada. |

O checkout jmafort é GPL-2.0. A referência de menu serve de especificação de comportamento. Só incorporar trechos de dependências com licença compatível e proveniência confirmadas. Os módulos e exemplos restantes entram por implementação própria ou dependência compatível, conforme o [plano gráfico](../GRAPHICS-UPSTREAM.md).

A [matriz de paridade do menu](../MENU-PARITY.md) registra opções do jmafort e do CDOS por área, o equivalente no Xbox e a próxima lacuna.

| Etapa | Escopo | Estado e aceite |
| --- | --- | --- |
| 0. Consolidação | F1, Stage Select nativo, prompts de teclado, cache, PNG/mipmaps, opção da fada, manifesto do launcher | Código integrado. Nove testes CTest e a suíte local passaram na candidata anterior ao roadmap. Confirmar na candidata atual F1, idioma, reports, saves normais, prompts, fada desligada/ligada/desligada e outro Devil. Confirmar o Stage Select com dois teleportes nativos e uma porta depois de cada chegada. |
| 1. Sombra, água e nuvens | Sombra original do Hector pelo stencil e 4× MSAA, personagem separado de sombra de DXR. Issue #4 investigada na ponte e na varanda de Abandoned Castle. | Há correção de escala e toggle da sombra. Falta prova em jogo de sombra nos pés, sem duplicação ou projeção deslocada, em chão/parede e múltiplos aspectos. Registrar captura com packs desligados e avaliar neblina/transparência, culling, sampler e UV sem presumir a causa da issue #4. |
| 2. Alcance e neblina | Presets 100/150/200/400%, fog independente e opção desligada, preservando FOV e câmera do CCOD. | Referência em `src/game/view.cpp` do jmafort. Identificar os pontos que o jogo reescreve e restaurar o estado original ao desativar ou trocar de sala. Validar interior, área aberta, transição, cutscene e efeitos que dependem de fog. |
| 3. Cena 3D independente da interface | Render targets de cena, profundidade, tamanhos viewport/scissor separados, composição de HUD/F1/minimapa na resolução final. | O CCOD já escala viewport por eixo. Adaptar a seleção de tamanho da cena na passagem D3D12 real. HUD original também precisa de identificação. Validar 4:3, 16:9, ultrawide, resize, troca de modo, texto nítido e caminhos de frameskip/captura. |
| 4. Materiais dos packs | Nomes PCSX2, normal, ORM e altura/parallax. Compatibilidade dos hashes Xbox, DDS/PNG/BMP e sobrescritas PT-BR. | O carregamento base PNG/DDS/BMP está integrado. Adaptar resolução por material, formatos e ligações no shader. Validar um pack existente, cada mapa isoladamente, textura sem material, alpha e ausência de mudança no HUD. |
| 5. TAA, FSR e DLSS | Cor, profundidade, movimento, jitter, máscara reativa, reset de histórico e saída antes do HUD. TAA próprio como fallback. FSR temporal e DLSS via integração suportada. | O PR #27 contém protótipos. Validar primeiro motion/depth/debug views e estabilidade em giro de câmera, corte, partículas, menus, pausa, warp e mudanças de resolução. Depois confirmar cada opção com GPU/driver registrados e fallback automático. |
| 6. HDR e geração de quadros | HDR no swapchain com espaço de cor e tone mapping, SDR de fallback, HUD com luminância controlada. Frame generation após resolução e sincronização válidas. | Validar em tela HDR e SDR, troca de monitor, resize, resolução e alt-tab. Validar geração de quadros separadamente de speedhack/frameskip, com suporte e fallback por GPU. |
| 7. Ray tracing | AO e fallback, captura de geometria, BLAS/TLAS, despacho DXR e composição. Sombras/reflexos/iluminação separadamente. | O DXR existente contém placeholders. Provar despacho e efeito em uma cena, atualização ao trocar de sala, falha segura sem DXR e independência da sombra stencil do Hector. |
| 8. Controls and profiles | Digital controller and keyboard/mouse mapping, deadzone, camera-wheel zoom and inversion, focus/cursor handling; orbital mode removed. | Current candidate implements these bounded controls; native acceptance remains pending. Full analog profiles, hot-plug, automatic glyphs and DualShock USB/Bluetooth behavior need separate evidence. FSR 1 spatial upscaling was removed due to unwanted zoom; current presentation AA modes are Off, Spatial, Supersampling and experimental Scene smoothing. |
| 9. Paridade de opções do CDOS | Preservar as seis abas e a busca. Agrupar tela/aspecto, monitor, escala e área segura, VSync, filtros e presets visuais, áudio, pausa/mute sem foco, controles, mods, cheats, desempenho e diagnóstico. Avaliar música por área/jukebox, presets de HUD, importação/organização de mods, perfis e backups. | Reaproveitar as opções equivalentes já existentes no Xbox. Recursos de duas telas, toque, Magic Seals, Slot-2, patch de ROM e formatos .dsv/.sav são específicos do NDS. Vulkan nativo e interpolação do CDOS entram como avaliação de arquitetura, com pouco acoplamento à primeira entrega D3D12. Aceite: matriz de opções, padrão, persistência, restauração, busca e PT-BR/EN. |
| 10. Speedhack e macros | Preservar 0,5×–4× e frameskip, adicionar atalhos e perfis de turbo/macros de controle opt-in. Tecla física, cancelamento, conflitos, foco e pausa. | Speedhack já existe com relógio e frameskip. Não foi identificado sistema completo de macros no Xbox nem confirmado um equivalente no CDOS auditado. Provar timer, áudio, lógica a 1× e velocidades alteradas, e ausência de entradas presas após cancelamento/desconexão. |
| 11. Save state e load state | Estado real de CPU/memória guest, threads/temporizadores, I/O, áudio e estado GPU necessário ou reconstruível. Formato com versão/hash, slots, compatibilidade, gravação atômica, retorno seguro em falha. Separar saves normais e snapshots. | O Quick Save experimental atual grava preferências. O formato do NDS serve de referência de UX, com implementação própria Xbox. Provar round-trip em uma sala e transição, após reiniciar, em slots isolados, e rejeição de arquivo corrompido/incompatível com saves normais intactos. Preservar F8 para relatos. |
| 12. Fechamento | Issues #4, #19, #20, #22, vídeos HD externos com timing e PT-BR, opções de acessibilidade, embalagem e validação da campanha. | #19 passou fixture do fork; falta survey em jogo. #22 passou esquema e pacote sintético; falta instalação limpa real. Validar vídeo se integrado, áudio, controles, saves, mods, RecompLauncher e máquinas com e sem os recursos de GPU. |

## Critério para promover a versão

A etapa 2 tem opções no F1 e o ajuste nativo de alcance e fog. Falta confirmar visualmente a distância, mudança de sala, restauração dos valores originais e o céu quando a neblina está desligada.

A etapa 1 já tem a adaptação da grade 2×/4× do jmafort e diagnóstico F3 de sombra. Build e testes focados passaram. A posição da sombra ainda precisa de confirmação em jogo.

Executar build Release limpa, regressão Windows e testes de código-fonte aplicáveis na revisão exata. Registrar GPU/driver e combinações realmente testadas. Cada motor precisa produzir efeito observável no D3D12 ativo e ter fallback testado nas GPUs sem suporte. Para release, comprovar campanha e isolamento de save, gerar a embalagem com a ferramenta pública, conferir integridade e testar instalação limpa do ZIP. Separar resultados de build, testes automatizados, gameplay e distribuição. O dono abre o jogo nos testes manuais.

---

## Histórico da consolidação inicial

# Consolidation roadmap

- [x] Inventory all original branches and compare ancestry/changed paths.
- [x] Preserve exact main and development recovery refs.
- [x] Create a two-parent integration candidate without rewriting either branch.
- [x] Restore full F1 interface and native-only Stage Select; block misleading Quick Save activation.
- [x] Reconcile English homepage and language guides with actual experimental status.
- [x] Add existing Stage Select test to source-only CI and keep Release assertions active; extend development CI coverage.
- [x] Execute targeted Clang/GCC tests and compare relevant source blob hashes; record snapshot Python test limits.
- [x] Obtain successful five-workflow PR CI on snapshot 5704e45, including Linux/Windows standalone regression, public hygiene and packaging.
- [ ] Revalidate current head after follow-up documentation/CI changes; inspect CodeQL and dependency findings.
- [ ] Build full Windows recomp with original SDK and user's legal game copy; confirm hook registration, F1 pages, input, graphics, normal saves and native transition with disposable saves.
- [ ] Review Quick Save prototype and graphics pipeline only for consolidation/defects; no new feature work.
- [x] Complete exact changed-path blob comparisons for all legacy refs (99 records).
- [ ] Complete semantic/provenance review of differing files and absent publish/public-safe work. Archive or delete only proven redundant branches after review.
- [ ] Merge reviewed integration into development preserving both histories. Re-run checks on resulting head.
- [ ] Promote development to main only with release evidence, independent review where required, and confirmed distribution rights; preserve both permanent branches.

No force push, branch deletion or release publication in this candidate. The scope is stabilization, not expansion.

### CI and integration follow-up

- [x] Inspect initial PR Actions: four workflows passed; CodeQL failed on a version mismatch.
- [x] Align both CodeQL actions on the verified v4.39.5 SHA and group Dependabot updates.
- [x] Remove the unsupported graphics SDK callback and quarantine unlinked replacement-menu and experimental renderer sources from the host build.
- [x] Remove Quick Save prototype self-test and unlinked standalone test from active test paths; remove presentation-thread prototype tracking.
- [x] Compare exact blobs for four legacy automation branches (eight changed-path comparisons).
- [x] Re-run candidate CI on 5704e45: 5/5 workflows passed; both CodeQL languages uploaded results.
- [x] Restore previously present /tools Dependabot scope and development advanced-quality push coverage.
- [x] Document local Windows acceptance procedure and repository protection findings.
- [ ] Verify current-head CI, inspect alert inventory, apply branch protections through repository administration, and collect local native build/gameplay evidence.

### Stable release preparation and security review

- [x] Verify five successful workflows on snapshot 4459ac3.
- [x] Inspect PR security review; address alert #8 with seven-day version-update cooldown for all Dependabot scopes.
- [x] Register release v1.0.0 plan in separate PR #30.
- [ ] Confirm the cooldown finding clears on the new head; review full alert inventory through authorized GitHub Security access.
- [ ] Rerun exact-head CI and native acceptance gates before any merge. Do not treat green workflow conclusions as zero alerts.

### Distribution and documentation follow-up

- [x] Confirm five successful workflows on 8366a20 and resolved cooldown review thread.
- [x] Correct offline kit document/legal-notice inventory and add synthetic full-kit regression.
- [x] Reconcile documentation language tests with split homepage and English engineering docs; fix manifest links and run doc checks in CI.
- [ ] Verify latest exact-head checks and any new findings; test actual Windows public kit and verify redistribution rights.

## Stable v1.0 integration gates — 2026-12-05

- [x] Preserve all three PR heads and main/development ancestry in one review candidate.
- [x] Reconcile landing pages, current camera/FSR/HUD descriptions, and evidence-card methodology; add deterministic SVG verification to existing regression CI.
- [ ] Verify combined-head CI, CodeQL and dependency findings; require review and provenance clearance.
- [ ] Owner-operated native Windows build, F1, normal saves, aspect ratio, mouse, native warp and rendering regression acceptance.
- [ ] Merge via merge commit into development only when applicable gates pass; preserve old PRs until verified incorporated.
- [ ] Complete campaign, performance and package QA, then beta/RC and explicitly approved stable release. Optional temporal graphics, advanced materials, save states and Linux are not mandatory for Windows v1.0 unless included in the approved scope.

## Integrated audit remediation

- [x] Verify five exact-snapshot workflows and job logs; audit all 20 branch refs and divergent path records.
- [ ] A-03: prevent repeated cursor display-counter drift; add regression and native focus/menu tests.
- [ ] A-04: reconcile wheel zoom mode contract and persisted bounds; validate every supported camera mode.
- [ ] A-01/A-07/A-08: security findings, provenance, independent review and owner-side protection policy.
- [ ] A-02/A-05/A-11/A-12: exact-head native build, full local suite, gameplay, saves, graphics and performance.
- [ ] A-06/A-10: authorized package and clean launcher install, visual/artwork review. Verify all checks on the final head before a reviewed development merge.
