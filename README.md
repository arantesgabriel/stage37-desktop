# Stage37 Desktop • Windows x64
Versão 1.1.0 para uso pessoal, independente do projeto de William Teclado. Uso offline. Não publique os binários ou os sons sem revisar as licenças. Testes de bancada não substituem ensaio.

![Stage37 Desktop](docs/vst3.png)

## Instalar no notebook de palco

**O que levar:** copie o pacote local `Stage37-Desktop-Win64.zip` e, se quiser restaurar suas configurações, a pasta de dados descrita abaixo. O ZIP gerado por **Code → Download ZIP** no GitHub traz os fontes. Para gerar o executável a partir deles, consulte [BUILD.md](BUILD.md). Quem já tem o pacote Win64 não precisa de compilador, Node, Python, internet, fontes instaladas ou biblioteca de samples externa.

1. Confira em **Configurações → Sistema → Sobre** se o Windows é de 64 bits e o processador é x64. Prepare o notebook antes de ir para o local sem internet.
2. Se faltar o runtime ou aparecer erro de MSVCP140.dll ou VCRUNTIME140.dll, use o [Visual C++ Redistributable x64 oficial da Microsoft](https://aka.ms/vc14/vc_redist.x64.exe). Leve o instalador no pendrive se necessário. Não baixe DLLs avulsas. Para ASIO, use o driver oficial do modelo real da interface, se disponível.
3. Extraia **todo** o pacote em uma pasta local gravável, por exemplo `Documentos\Stage37`. O EXE abre sozinho. O pacote também inclui a pasta `Stage37 Desktop.vst3` para a DAW. Não execute de dentro do ZIP. Os hashes SHA-256 dos binários estão em SHA256SUMS.txt. Para conferir o EXE, abra o PowerShell na pasta extraída e use `Get-FileHash '.\Stage37 Desktop.exe'`.
4. **Migrar timbres salvos e CCs**. Com o app e a DAW fechados nos dois computadores, use Win+R e abra `%APPDATA%\Stage37 Desktop` no computador antigo. Copie **Performances** e **favoritos.txt**, se existir. No notebook, abra o EXE uma vez e feche. Faça backup antes de mesclar na mesma pasta do notebook. Não substitua arquivos de mesmo nome sem conferir. Abra uma performance para recuperar seus CCs e canal. Deixe o arquivo .settings do notebook intacto para evitar copiar hardware e janelas do outro PC. As sessões do plugin acompanham os projetos salvos na DAW.
5. Abra **Ajustes** (ícone de controles à direita), selecione o hardware novamente e faça o teste abaixo. Para salvar, use o ícone de disquete ao lado do nome. O ponto e filete laranja identificam o destino da biblioteca. O botão de energia aceso indica que o layer toca. Use −/+ ao lado de OITAVA.
6. Antes do ensaio, desligue a internet, reabra o instrumento, carregue sua performance e teste as quatro camadas e o pedal. Siga o checklist incluído no pacote. Se não houver áudio, confirme a faixa de saída, canal e MIDI ativo. Se a DAW reconhecer uma versão antiga, feche-a, confira se existe outra cópia do bundle no caminho de busca, substitua o bundle inteiro e reescaneie.

## Tocar pelo standalone
1. Extraia o ZIP para uma pasta sua. Abra **Stage37 Desktop.exe**. Não há instalação, conta, serviço ou atualização de firmware. Use Windows x64 com Microsoft Visual C++ Redistributable x64 compatível com MSVC 14.52. Os binários não são assinados.
2. Comece com volume físico baixo. Conecte o Spring Control 49 como MIDI e a T1 Q12 como saída. Confira os nomes reais no Windows. Em **Ajustes → Áudio e entradas MIDI**, marque a entrada do controlador e escolha o driver e a saída estéreo da interface. Em equipamentos multicanal marque o par L/R. O aplicativo não usa entrada de áudio.
3. Experimente **Windows Audio** (WASAPI compartilhado) para tocar junto com VS ou clique. Use a taxa do dispositivo, normalmente 44,1 ou 48 kHz, e 256 frames se disponível. Se houver estalos, teste 512. Se a resposta estiver lenta, teste 128. A 48 kHz, 256 frames representam 5,33 ms de um buffer, sem contar driver, USB, conversão e motor. O modo compartilhado pode fixar o buffer. ASIO exige driver oficial que corresponda ao dispositivo. Não há driver no pacote.
4. Deixe **Canal MIDI → Omni** inicialmente. Toque uma nota e observe MIDI e as duas barras de saída. Confira pedal CC64, modulação CC1 e bend de ±2 semitons. Sem sinal, verifique o canal, a entrada, o layer ligado, a saída e os volumes. Use **PANIC** ou Esc para silenciar, depois **Ajustes → Reabrir dispositivo** se necessário.

## Biblioteca e controles
Clique em **Layer A**, **Layer B**, **Layer C** ou **Layer D** para escolher o destino. Pesquise pelo nome ou categoria (Ctrl+F) e clique em um timbre ou pressione Enter na busca. As setas percorrem os resultados filtrados. A estrela de cada painel alterna o favorito desse som. **Favoritos** filtra a lista local. O número da lista começa em 001 e equivale ao índice do inventário mais um. OBOE 021 é FM e OBOE 054 é FMini-1.

Ative cada layer adicional pelo ícone de energia. Ajuste volume, oitava de −2 a +2, Cutoff e Reverb. À direita ficam os efeitos próprios do timbre, Release de piano e a rotação Leslie quando aplicáveis. No órgão, o botão em Lenta segue a posição do knob Leslie de 0% (lenta) até 100% (rápida). Rápida força a velocidade máxima em qualquer posição. Arraste, edite o número ou dê duplo clique para restaurar. O Master afeta a soma. A troca de timbre ou de ativação interrompe as notas do par correspondente (A/B ou C/D) com uma transição curta. Solte o pedal e toque novamente. Evite trocas no meio de notas sustentadas.

### MIDI Learn e Soft Takeover
Clique com o botão direito no knob, fader, Master, oitava, ativação ou rotação Leslie. Escolha **Learn MIDI CC** e mova o controle físico. A primeira mensagem associa o CC, sem pular para a posição física nos controles contínuos. Se aparecer Pickup, mova lentamente até alcançar ou cruzar o valor mostrado. A partir daí os movimentos controlam o parâmetro. Ao carregar uma performance ou alterar o valor pelo mouse, a proteção volta a atuar. Use CC absoluto de 0 a 119, exceto 1 e 64. Para CC nos botões, valores 0–63 desligam e 64–127 ligam.

Nos botões de ativação e rotação também há **Learn MIDI Note**. A primeira tecla associa, as próximas alternam o botão. Essa nota não toca timbre. O canal é global em Ajustes. Reaprender um CC ou nota transfere a associação. Use o menu contextual para consultar ou remover, Esc para cancelar. O botão MIDI Learn do topo continua disponível. O host deve encaminhar os CCs.

**Salvar** registra no mesmo arquivo os quatro timbres, controles, Master, canal, CCs e notas aprendidas. Escolha outro nome para manter mapas diferentes. No VST3, salve também o projeto da DAW. Presets da versão 1.0 abrem com C e D desligados. Guarde uma cópia antes de regravar na versão nova.

## Performances, backup e recuperação
Edite o nome no campo Performance e use **Salvar**. Escolha na lista para abrir. Um nome repetido substitui o arquivo e guarda a versão anterior em .bak. Carregar substitui o mapa atual pelo que foi salvo. Os favoritos são separados e compartilhados localmente. Com os aplicativos fechados, copie **%APPDATA%\Stage37 Desktop** (Performances, favoritos.txt e Stage37 Desktop.settings). Para recuperar uma versão, preserve o arquivo atual e renomeie uma cópia do backup para .stage37. Arquivos inválidos podem ser ignorados. Um estado inválido não deve substituir o atual.

## Usar na DAW
Com o host fechado, copie **a pasta inteira Stage37 Desktop.vst3** para uma pasta VST3 reconhecida pelo host. O caminho de sistema usual é `C:\Program Files\Common Files\VST3` e pode exigir administrador. Reescaneie e abra Stage37 Desktop como instrumento em uma pista MIDI com saída estéreo. Escolha áudio, buffer e MIDI no host. Para usar Numa ou Kontakt, abra cada instrumento em sua própria pista no mesmo host compatível. Controle os canais e a monitoração para evitar dobrar notas. Stage37 não é uma biblioteca NKI.

## Remover ou voltar de versão
Feche os programas. Retire o bundle completo da pasta de plugins e remova a pasta extraída. As configurações permanecem no AppData. Para rollback recoloque a cópia anterior do bundle, do EXE e do backup de configuração e reescaneie. Preserve uma cópia do projeto da DAW antes de trocar versões.

Veja BUILD.md e THIRD_PARTY_NOTICES.md no projeto. Use HARDWARE_CHECKLIST.md (em docs no repositório) antes do primeiro ensaio.

