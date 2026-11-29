# Feature assurance

English · [Português (Brasil)](#pt-br)

The [feature audit](FEATURE_STATUS.md) records the scope and the available evidence for each item. Adapted from the [Dawn of Sorrow quality policy](https://github.com/Neguchads/cdos-nintendods-recomp/blob/main/docs/FEATURE_ASSURANCE.md).

| Status | Meaning |
| --- | --- |
| Gameplay documented | A linked record describes the behavior observed in the game. The claim is limited to that scenario and platform. |
| Automated evidence | A linked test or self-test exercises the stated behavior. Gameplay confirmation remains pending. |
| Open | A report, proposal, or platform scenario still needs evidence or resolution. |

### Issue and PR triage

1. Check existing issues, pull requests, release notes and the audit. Add evidence to an existing report when it covers the same behavior.
2. Record an expected outcome and a reproducible scenario. Link the issue and assign a stable audit ID for tracked requirements or regressions.
3. Record the tested release or commit, platform, relevant settings, procedure, result and limitations. Keep the existing status when a build, closed issue or merged PR leaves its acceptance criterion unverified.
4. Update the audit in the implementation PR when evidence changes. Keep the changelog and releases as historical records.

CI uses synthetic fixtures and source-only builds. See [CI automation](CI_AUTOMATION.md) and [stable release integrity verification](AUTOVERIFY.md) for their respective scope. For gameplay reports, use files you can share and remove personal paths or data from diagnostics.

<a id="pt-br"></a>

# Política de qualidade

A [auditoria de funcionalidades](FEATURE_STATUS.md#pt-br) registra o escopo e as evidências disponíveis por item. A política foi adaptada do [Dawn of Sorrow](https://github.com/Neguchads/cdos-nintendods-recomp/blob/main/docs/FEATURE_ASSURANCE.md).

| Estado | Significado |
| --- | --- |
| Gameplay documentado | Um registro descreve o comportamento observado no jogo. A confirmação vale para o cenário e a plataforma registrados. |
| Evidência automatizada | Um teste ou autoteste vinculado cobre o comportamento descrito. A confirmação em jogo segue pendente. |
| Em aberto | O relato, proposta ou cenário de plataforma ainda precisa de evidência ou resolução. |

### Triagem de issues e PRs

1. Consulte issues, PRs, notas de versão e a auditoria. Acrescente evidência a um relato existente quando ele tratar do mesmo comportamento.
2. Registre um resultado esperado e um cenário reproduzível. Vincule a issue e atribua um ID estável na auditoria aos requisitos ou regressões acompanhados.
3. Registre versão ou commit, plataforma, configurações relevantes, procedimento, resultado e limitações. Mantenha o estado quando o build, o fechamento da issue ou o merge ainda deixar o critério de aceitação pendente.
4. Atualize a auditoria no PR de implementação quando surgirem novas evidências. Preserve o changelog e as releases como registros históricos.

A CI usa dados sintéticos e builds de código-fonte. Consulte a [automação da CI](CI_AUTOMATION.md#pt-br) e a [verificação de integridade de releases estáveis](AUTOVERIFY.md). Em relatos de gameplay, anexe arquivos que você pode compartilhar e remova caminhos pessoais e dados privados dos diagnósticos.
