# Feature audit

English · [Português (Brasil)](#pt-br)

Initial inventory from the public guide and open issues at baseline `3578409`. This is a scoped inventory. The campaign still needs end-to-end validation. See the [maintenance policy](FEATURE_ASSURANCE.md).

| ID | Area | Status | Acceptance criterion | Evidence and limits |
| --- | --- | --- | --- | --- |
| LOC-001 | PT-BR localization | Gameplay documented | Switch to Portuguese during play and confirm localized text, images and voices after reloading the relevant content. | [Historical Windows report](GUIDE.md#works-validated-in-game). Exact test revision was not recorded. |
| TEX-001 | HD4K and title textures | Gameplay documented | Enable HD4K and confirm matching textures and the HD title appear. | [Historical Windows report](GUIDE.md#works-validated-in-game). Exact test revision was not recorded. |
| UI-001 | English developer menu | Automated evidence | Toggle PT-BR / EN and confirm the labels fit the menu in game. | [Headless toggle test reported in guide](GUIDE.md#implemented-and-tested-waiting-for-in-game-confirmation). In-game label fit pending. |
| GPU-001 | Moving surfaces | Open | Reproduce with the reported settings and compare the same scene after a fix. | [Texture report](https://github.com/Neguchads/ccod-xbox-recomp/issues/4). |
| GPU-002 | Scene-only presentation filters | Automated evidence; gameplay pending | Enable experimental scene smoothing and scene sharpening. Confirm the full image framing and that HUD edges stay outside the scene filter. | At `fda88a8` on `fix/release-shadow-pacing`, the active D3D12 blit HLSL compiled as VS/PS 5.0; reflection checked the constant-buffer size and offsets. Release build and local tests passed (101 Python tests, 3 existing skips). Combined smoothing+sharpening uses two passes. Owner visual check is pending. [Spec](specs/graphics-scene-sharpening.md). |
| MAP-001 | CCODex Mortvia water survey | Open | Reproduce the reported packet counts in a second environment and record the fork revision and procedure. | [Issue #19](https://github.com/Neguchads/ccod-xbox-recomp/issues/19) records a run on the fork. The synthetic fixture was reproduced independently at fork revision `91c26185`. A second in-game survey remains pending. |
| GAME-001 | Optional fairy push toggle | Automated evidence | Compare off/on/off contacts with a fairy and confirm that a non-fairy companion still pushes. | The standalone contact contract test passed. Gameplay confirmation is pending. [Issue #20](https://github.com/Neguchads/ccod-xbox-recomp/issues/20). |
| PLAT-001 | Linux / Proton | Open | Record a clean start and a reproducible gameplay scenario with the tested build, distro, GPU driver and Proton version. | [Platform limitation](GUIDE.md#pc-requirements). |
| PLAT-002 | RecompLauncher integration | Ready | recomplauncher.json format 1 present and valid; SHA-256 and size to be filled at release. | [Manifest](../recomplauncher.json). Release asset pending v0.2.0 cut. |

<a id="pt-br"></a>

# Auditoria de funcionalidades

Inventário inicial baseado no guia público e nas issues abertas na revisão `3578409`. A campanha ainda precisa de validação de ponta a ponta. Consulte a [política de manutenção](FEATURE_ASSURANCE.md#pt-br).

| ID | Área | Estado | Critério de aceitação | Evidência e limites |
| --- | --- | --- | --- | --- |
| LOC-001 | Localização PT-BR | Gameplay documentado | Mudar para português durante a partida e conferir textos, imagens e vozes após recarregar o conteúdo correspondente. | [Registro histórico no Windows](GUIDE.md#funciona-validado-no-jogo). A revisão exata do teste não foi registrada. |
| TEX-001 | HD4K e texturas do título | Gameplay documentado | Ativar o HD4K e conferir as texturas correspondentes e o título em alta resolução. | [Registro histórico no Windows](GUIDE.md#funciona-validado-no-jogo). A revisão exata do teste não foi registrada. |
| UI-001 | Menu dev em inglês | Evidência automatizada | Alternar PT-BR / EN e conferir se os rótulos cabem no menu durante o jogo. | [Teste do seletor descrito no guia](GUIDE.md#feito-e-testado-falta-confirmar-no-jogo). A conferência em jogo está pendente. |
| GPU-001 | Superfícies em movimento | Em aberto | Reproduzir com as opções relatadas e comparar a mesma cena após uma correção. | [Relato de texturas](https://github.com/Neguchads/ccod-xbox-recomp/issues/4). |
| GPU-002 | Filtros de apresentação somente na cena | Evidência automatizada; gameplay pendente | Ligar a suavização experimental e a nitidez da cena. Confirmar enquadramento integral e HUD fora do filtro da cena. | Na revisão `fda88a8` da `fix/release-shadow-pacing`, o HLSL ativo do D3D12 compilou em VS/PS 5.0; reflexão conferiu tamanho e offsets do constant buffer. Build Release e testes locais passaram (101 testes Python, 3 skips já existentes). Suavização+nitidez usa dois passes. Falta conferência visual do dono. [Spec](specs/graphics-scene-sharpening.md). |
| MAP-001 | Levantamento de água do CCODex em Mortvia | Em aberto | Reproduzir as contagens de pacotes em outro ambiente e registrar a revisão do fork e o procedimento. | A [issue #19](https://github.com/Neguchads/ccod-xbox-recomp/issues/19) registra uma execução no fork. O teste sintético foi reproduzido de forma independente na revisão `91c26185` do fork. Falta um segundo levantamento em jogo. |
| GAME-001 | Opção para empurrão da fada | Evidência automatizada | Comparar contatos com a fada em desligado/ligado/desligado e confirmar que outro tipo de companheiro ainda empurra. | O teste isolado do contrato de colisão passou. Falta confirmar em jogo. [Issue #20](https://github.com/Neguchads/ccod-xbox-recomp/issues/20). |
| PLAT-001 | Linux / Proton | Em aberto | Registrar uma inicialização limpa e um cenário de jogo reproduzível com build, distribuição, driver e versão do Proton. | [Limite de plataforma](GUIDE.md#requisitos-de-pc). |
| PLAT-002 | Integração RecompLauncher | Pronto | recomplauncher.json formato 1 presente e válido; SHA-256 e tamanho a preencher no release. | [Manifesto](../recomplauncher.json). Release asset pendente do corte v0.2.0. |
