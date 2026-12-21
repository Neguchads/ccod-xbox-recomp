# Curse of Darkness — instruções para agentes

- Retomada. Confira `git status --short --branch` e leia o topo do [Handoff](docs/consolidation/HANDOFF.md). Consulte o [Roadmap](docs/consolidation/ROADMAP.md) para escolher a próxima entrega. Preserve alterações de outras sessões.
- Spec. Para feature, regressão, migração ou mudança de runtime, registre comportamento atual, escopo e critérios observáveis antes de editar. Use o [fluxo de contribuição](CONTRIBUTING.md) e o [modelo de spec](docs/specs/TEMPLATE.md). Para ajuste simples, a issue ou o PR pode conter a spec.
- Entrada real. Confirme o alvo compilado ao mexer em SDK/renderização. `src/common/d3d12_diagnostics.cpp` inclui o D3D12 ativo. Ao mexer no F1, acompanhe a navegação, busca, catálogo PT-BR/EN e restauração dos padrões.
- Prova. Use os testes existentes e cadastre regressão quando a suíte não cobrir a falha. Registre revisão, comandos, resultados e limites em `logs/verification/<data>-<tarefa>/verification.md` local. Atualize a auditoria e o Handoff quando o estado mudar.
- Runtime. O usuário abre e testa o jogo. Faça build e testes automatizados sem abrir o jogo. Use dados de teste isolados para saves, perfis e relatórios.
- Git. Confira a base no Handoff para PRs empilhados. Revise o diff e a licença dos arquivos trazidos de forks. Dados do jogo, código gerado, binários, saves, chaves, caminhos pessoais e evidências privadas ficam no ambiente local.


## Branch governance (English)

Follow [Chad Branch Governance](docs/BRANCHES.md). Preserve stricter gates and recovery refs; development is the only integration target. No agent ref deletion or administrative changes.
