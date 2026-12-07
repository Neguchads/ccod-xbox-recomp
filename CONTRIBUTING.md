# Contributing

English · [Português (Brasil)](#pt-br)

See the [repository layout and build configuration](docs/DEVELOPMENT.md) for folder ownership, shared settings and local overrides. Follow the [branch lifecycle](docs/BRANCHES.md): main and development are permanent; short-lived task branches target development through reviewed PRs.

1. **Orient.** Read the current [handoff](docs/consolidation/HANDOFF.md) and [roadmap](docs/consolidation/ROADMAP.md). Start from the documented branch and check the working tree. For a regression, reproduce the symptom with the same revision and configuration when available.
2. **Specify.** Use the [spec template](docs/specs/TEMPLATE.md) for features, difficult regressions and integration work. Give each acceptance criterion a reproducible check. A small fix can record the same information in its issue or PR.
3. **Implement.** Follow the active build path and existing code conventions. Keep work related to the spec together. Changes from a fork need a pinned revision, per-file provenance and the applicable notices.
4. **Verify.** Choose the checks below that match the change. Record the exact revision, command or procedure, result and limitation. The owner starts the game for manual tests in an isolated QA folder.
5. **Review.** Link the spec and evidence in the PR. Keep experimental behavior labelled in the [feature audit](docs/FEATURE_STATUS.md). Update the roadmap or handoff when the delivery state or next action changes.

| Area | Check |
| --- | --- |
| Documentation | `python -X utf8 -m unittest tools.test_doc_links` and `git diff --check` |
| Source-only C++ | Configure `cmake -S tools/ci -B out/source-tests -G Ninja -DCMAKE_BUILD_TYPE=Release`, build it, then run `ctest --test-dir out/source-tests --output-on-failure` |
| Native Windows | Use the pinned SDK and local game input, follow the [build guide](README.en.md#build-from-source), and run `tools/test-local.cmd` with the native toolchain. Set `CI=1` for the build script to suppress interactive launch. |
| Runtime behavior | Follow the [native validation procedure](docs/consolidation/NATIVE_VALIDATION.md) and the relevant scene or save-isolation criteria in the spec. |
| Packaging | Use the checked-in release tooling and its tests. Review [license scope](LICENSE_SCOPE.md) and [CI/release evidence](docs/CI_AUTOMATION.md) before distributing an artifact. |

Keep local assets, generated code, private configuration, saves and raw logs outside commits. Release claims distinguish compilation, automated tests, gameplay and a clean installation.

<a id="pt-br"></a>

# Como contribuir

1. **Localize a base.** Leia o [Handoff](docs/consolidation/HANDOFF.md) e o [Roadmap](docs/consolidation/ROADMAP.md). Confira a branch e o estado do Git. Para regressões, reproduza o problema com a revisão e configuração conhecidas quando estiverem disponíveis.
2. **Especifique.** Use o [modelo de spec](docs/specs/TEMPLATE.md) para features, regressões difíceis e integrações. Cada critério precisa de uma forma de verificação. Para um ajuste pequeno, registre isso na issue ou no PR.
3. **Implemente.** Siga o código compilado e as convenções existentes. Agrupe as mudanças da mesma spec. Ao aproveitar um fork, registre revisão, origem por arquivo e avisos de licença.
4. **Verifique.** Rode os checks pertinentes da tabela acima e registre revisão, comando, resultado e limites. Nos testes manuais, o dono abre o jogo na pasta isolada de QA.
5. **Revise.** Vincule spec e evidência no PR. Use a [auditoria de funcionalidades](docs/FEATURE_STATUS.md#pt-br) para o estado por recurso. Atualize Roadmap ou Handoff quando houver mudança de entrega ou de prioridade.

Mantenha assets locais, código gerado, configurações privadas, saves e logs fora dos commits. Registre separadamente compilação, testes automatizados, gameplay e instalação limpa.
