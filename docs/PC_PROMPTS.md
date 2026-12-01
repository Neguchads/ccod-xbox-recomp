# Experimental keyboard prompts

English · [Português (Brasil)](#pt-br)

Set `COD_PC_PROMPTS=1` before launching to opt into English keyboard labels in
selected inventory and frontend help strings. Without this variable, text lookup
is unchanged. This experiment also leaves original text in place when keyboard
input is disabled, a controller is connected, PT-BR is enabled, or the original
text language is not English.

Labels are read from the current keyboard bindings on each eligible lookup.
Aliases appear together without duplicates (for example, `Space / Enter` for A).
An unsupported key name leaves only its action tokens unchanged; unrelated
actions still receive keyboard labels. Only known button tokens and directional
pad phrases in the selected strings are replaced; other strings, image tokens,
formatting codes, and language behavior remain unchanged.

This does not change input behavior. In particular, it retains the original
physical B/A meaning of the DCD/CNL tokens. Native text surfaces may cache a
previous lookup until they are recreated. Runtime appearance has not been
validated; the standalone `pc_prompts` test checks formatting and eligibility
without game files.

<a id="pt-br"></a>

## Prompts experimentais de teclado

Defina `COD_PC_PROMPTS=1` antes de iniciar para ativar rótulos de teclado em
algumas mensagens de inventário e ajuda dos menus em inglês. Sem essa variável,
a consulta de texto permanece igual. O texto original também é mantido quando
o teclado está desativado, há um controle conectado, PT-BR está ativo ou o idioma
original do texto não é inglês.

Os rótulos usam as associações atuais de teclado a cada consulta. Atalhos para o
mesmo botão aparecem juntos sem duplicatas, como `Space / Enter` para A. Teclas
sem nome suportado mantêm os tokens daquela ação; outras ações continuam
recebendo rótulos de teclado. Apenas tokens conhecidos e frases sobre o
direcional nos textos selecionados são substituídos. Os outros textos, tokens
de imagem, códigos de formatação e idiomas permanecem iguais.

O comportamento da entrada não muda. DCD/CNL mantêm o significado físico
original B/A. O jogo pode guardar um texto consultado até recriar a tela.
A aparência no jogo ainda não foi validada. O teste independente `pc_prompts`
verifica formatação e elegibilidade sem arquivos do jogo.
