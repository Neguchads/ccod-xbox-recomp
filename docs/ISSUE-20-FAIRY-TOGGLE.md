# Issue #20 — Toggle opt-in: fada não empurrar o Hector

## Contexto
O `Havenkeeper` prototipou e testou em seu fork uma mudança para impedir que a fada (NPC) empurre o Hector durante o jogo. A proposta é um toggle opt-in (`default-off`) para não alterar o comportamento vanilla por padrão.

## Especificação

### Nova opção no menu dev / settings
```
[ ] Fada não empurra o Hector   (default: OFF)
```

### Arquivo de configuração (`config/game.toml`)
```toml
# Evita que a fada empurre o Hector (default: off para manter comportamento vanilla)
fairy_no_push_hector = false
```

### Implementação esperada
- Variável atômica `dev::fairy_no_push_hector` (ou similar) em `dev_runtime.h`
- Carregamento/salvamento no `dev_runtime.cpp` (funções `Load()`/`Save()`)
- Hook no código de colisão/movimento da fada para verificar a flag antes de aplicar empurrão
- Default: `false` (comportamento vanilla preservado)

### Testes
- Toggle no menu dev funciona (liga/desliga)
- Com toggle OFF: fada empurra Hector como no jogo original
- Com toggle ON: fada não empurra Hector
- Configuração persiste entre sessões (salva no settings.toml)

## Status
- Protótipo: pronto (fork do Havenkeeper, já testado por ele)
- PR: pendente (aguardando Havenkeeper abrir após revisão)
- Merge: pendente

---

*Documento gerado em 01/12/2026. Baseado na Issue #20 e discussão com o Havenkeeper.*