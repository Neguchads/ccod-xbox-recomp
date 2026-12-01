# Castlevania COD Recomp - Áreas de Teste (Campanha)

## Visão Geral
Este documento documenta as 10 áreas da campanha principal em ordem de progressão, para testes de correções gráficas (Issue #4, PR #17, validações visuais).

Objetivo: ter evidências visuais organizadas (prints/F3) de cada área, permitindo comparar "antes/depois" de correções em texturas, shaders, mipmaps, etc.

---

## Ordem de Progressão

| # | Área | Chefes Principais | Foco do Bug #4 (texturas) |
|---|------|------------------|---------------------------|
| **1** | **Abandoned Castle** (Castelo Abandonado) | Crazy Armor / Trevor (2ª visita) | ✅ Texturas em água e nuvens (objetivo principal) |
| **2** | Baljhet Mountains (Montanhas de Baljhet) | Wyvern | Texturas de céu/montanhas |
| **3** | Garibaldi Temple (Templo de Garibaldi) | Legion, Nuculais (subsolo, opcional) | Texturas escuras/stone |
| **4** | Mortvia Aqueduct (Aqueduto de Mortvia) | Skeleton Diver | Texturas água + anfitrião |
| **5** | Forest of Jigramunt (Floresta de Jigramunt) | Minotaurus | Texturas folhagem |
| **6** | Cordova Town (Cidade de Cordova) | Isaac (1º encontro) | Texturas urbanas |
| **7** | Eneomaos Machine Tower (Torre da Máquina de Eneomaos) | Saint Germain | Texturas mecânicas |
| **8** | Aiolon Ruins (Ruínas de Aiolon) | Trevor (1º encontro) | Texturas ruínas |
| **9** | Infinite Corridor (Corredor Infinito) | Dullahan | Texturas corridor/ghost |
| **10** | Dracula's Castle (Castelo do Drácula) | Isaac, Death, Dracula (2 fases) | Texturas finais do jogo |

---

## 📸 Protocolo de Captura por Stage

Para cada stage, recomenda-se capturar:

### 1. Print de Tela Inteira
- Tecla: `Print Screen` (no emulador) ou captura de hardware
- Arquivo: `stage01_abandoned_castle_full.png`
- Pasta sugerida: `registros/`

### 2. Print F3 (Zoom na textura crítica)
- Tecla: `F3` (no emulador Xenia/CXBX)
- Objetivo: apontar para a textura problemática
- Arquivo: `stage01_abandoned_castle_textura.png`
- Foco: água/nuvens (Stage 1), ou a textura característica de cada área

### 3. Testes com Toggle
Para cada stage, testar combinação desses settings:

```
HD4K: ON / OFF
Shader cache: ON / OFF
Texturas PNG: ON / OFF (agora com PR #17)
Mipmaps: ON / OFF (agora com PR #17)
```

### 4. Anotações por Stage
Preencher este modelo:

```
# STAGE 1 - Abandoned Castle
Data: DD/MM/AAAA

# Pontos F3 críticos:
1. Ponte - lado esquerdo, nível médio da água
   - HD4K: ON -> Textura: [descrever]
   - HD4K: OFF -> Textura: [descrever]
   
2. Sacada 2º andar - canto direito, visão para lua
   - HD4K: ON -> Textura: [descrever]
   - HD4K: OFF -> Textura: [descrever]

# Configurações testadas:
- [ ] HD4K ligado/desligado
- [ ] Shader cache ligado/desligado
- [ ] PNG ligado/desligado
- [ ] Mipmaps ligado/desligado

# Evidência:
- Print full: registros/stage01_abandoned_castle_full.png
- Print F3: registros/stage01_abandoned_castle_textura.png
- Vídeo before/after: [link ou "não gravado"]
```

---

## 🎮 Integração com o Fluxo de Trabalho

### Antes do PR #17 (sem PNG/mipmaps):
- Testar apenas: HD4K + Shader cache
- Foco: Issue #4 (texturas água/nuvens em Abandoned Castle)

### Depois do PR #17 (com PNG/mipmaps):
- Testar todas as combinações acima
- Validar texturas em TODAS as 10 áreas
- Confirmar que não regressou nada

### Checklist por Stage:
```
[ ] Entrar na área
[ ] F3: apontar para textura crítica
[ ] Print tela completa
[ ] F3: zoom na textura
[ ] Print close-up
[ ] Testar HD4K (On/Off)
[ ] Testar Shader cache (On/Off)
[ ] Testar PNG/Mipmaps (On/Off) ✨ NOVO
[ ] Anotar resultados
[ ] Próximo stage
```

---

## 📁 Estrutura de Pastas Sugerida

```
Castlevania COD Recomp/
├── docs/
│   ├── STAGES.md            ← Este arquivo
│   ├── FEATURE_STATUS.md
│   └── ...
├── registros/               ← Pasta de prints/F3 (criar)
│   ├── stage01_abandoned_castle/
│   │   ├── full.png
│   │   └── texture.png
│   ├── stage02_baljhet_mountains/
│   │   ├── full.png
│   │   └── texture.png
│   └── ... (etapas 3-10)
├── tools/
│   └── test_*.cpp           ← Testes C++ automatizados
├── docs/
│   └── GRAPHICS-UPSTREAM.md
└── ...
```

---

## 🔄 Como Usar com o PR #17

1. **Fechar PR #17** primeiro (corrigir gate bilíngue + registrar testes)
2. **Compilar com as novas features**: shader cache + PNG + mipmaps
3. **Rodar o protocolo** em todas as 10 áreas
4. **Comparar resultados** antes/depois
5. **Documentar** no `registros/` pasta
6. **Cortar v0.2.0** com o checklist completo

---

## 🐛 Problema Conhecido (Issue #4)

### Stage 1 - Abandoned Castle (prioridade máxima)
- **Bug**: Texturas quebradas em água e nuvens em movimento
- **Pontos F3**: Ponte (água) + Sacada 2º andar (nuvens/lua)
- **Expected**: Texturas transparentes, visíveis detalhes
- **Actual (sem fix)**: Texturas piscando/quebradas

### Após o fix:
- Confirmar em todas as stages que as texturas agora aparecem corretamente
- Verificar se algum stage teve regredência

---

## 💡 Dicas Rápidas

- **Comece pelo Stage 1** (Abandoned Castle) - é o Issue #4 reportado por jogador
- **Use slots de save diferentes** para cada stage no emulador
- **Nomeie arquivos**: `stageXX_areadescricao_tipo.png`
- **Tire prints F3** nas áreas críticas antes/depois de cada toggle
- **Ao final**, terá 20+ prints (2 por stage × 10 stages) = evidência sólida

---

## 📋 Próximos Passos

1. [ ] Fechar PR #17 (gate bilíngue + testes C++)
2. [ ] Compilar com shader cache + PNG + mipmaps
3. [ ] Aplicar protocolo de captura em todas as 10 stages
4. [ ] Preencher fichas de teste em `registros/`
5. [ ] Verificar Issue #4 em todas as stages
6. [ ] Cortar v0.2.0 com manifestação completa

---

*Documento gerado em 01/12/2026. Para atualizações, modificar docs/STAGES.md e commitar.*