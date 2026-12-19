# Stage37 Desktop • Windows x64

## Instalar no notebook

1. **[Baixar o instalador Stage37-Setup-x64.exe](https://github.com/arantesgabriel/stage37-desktop/releases/latest/download/Stage37-Setup-x64.exe)** no notebook com Windows 10 ou 11 x64.
2. Feche o Stage37, execute o arquivo e clique em **Instalar**. Ao concluir, deixe **Abrir Stage37 Desktop** marcado. O instalador cria um atalho na Área de Trabalho e no menu Iniciar. Não precisa instalar Visual Studio, bibliotecas de timbres ou fontes.
3. Conecte o controlador e a interface. Com o volume físico baixo, abra **Ajustes → Áudio e entradas MIDI**, escolha a saída e marque a entrada MIDI. Toque uma nota.

Versão 1.1.0 independente. Funciona offline. O instalador atende o usuário atual e instala apenas o standalone em `%LOCALAPPDATA%\Programs\Stage37 Desktop`. Para remover, abra **Aplicativos instalados** no Windows. As performances ficam preservadas. O instalador não é assinado digitalmente. Se o Windows alertar, confirme a procedência e compare o SHA-256 com SHA256SUMS.txt na [Release](https://github.com/arantesgabriel/stage37-desktop/releases/latest). Não desative as proteções do computador.

**O botão Code → Download ZIP fornece os fontes.** Para tocar, use o instalador acima. Para compilar ou gerar também o VST3, veja [BUILD.md](BUILD.md). Fontes e licenças disponíveis na Release. Não há garantia de compatibilidade com todo equipamento.

### Levar performances e mapeamentos

Com o aplicativo fechado nos dois computadores, abra `%APPDATA%\Stage37 Desktop` com Win+R. Copie **Performances** e **favoritos.txt** do antigo para a mesma pasta do notebook após abrir e fechar o aplicativo uma vez. Guarde um backup antes de mesclar. Não copie o .settings de outra máquina. Abra a performance no notebook para restaurar canal e CCs. Drivers e dispositivos são locais.

## Tocar pelo standalone
1. Comece com volume físico baixo. Conecte o Spring Control 49 como MIDI e a T1 Q12 como saída. Confira os nomes reais no Windows. Em **Ajustes → Áudio e entradas MIDI**, marque a entrada do controlador e escolha o driver e a saída estéreo da interface. Em equipamentos multicanal marque o par L/R. O aplicativo não usa entrada de áudio.
2. Experimente **Windows Audio** (WASAPI compartilhado) para tocar junto com VS ou clique. Use a taxa do dispositivo, normalmente 44,1 ou 48 kHz, e 256 frames se disponível. Se houver estalos, teste 512. Se a resposta estiver lenta, teste 128. A 48 kHz, 256 frames representam 5,33 ms de um buffer, sem contar driver, USB, conversão e motor. O modo compartilhado pode fixar o buffer. ASIO exige driver oficial que corresponda ao dispositivo. Não há driver no pacote.
3. Deixe **Canal MIDI → Omni** inicialmente. Toque uma nota e observe MIDI e as duas barras de saída. Confira pedal CC64, modulação CC1 e bend de ±2 semitons. Sem sinal, verifique o canal, a entrada, o layer ligado, a saída e os volumes. Use **PANIC** ou Esc para silenciar, depois **Ajustes → Reabrir dispositivo** se necessário.

## Biblioteca e controles
Clique em **Layer A**, **Layer B**, **Layer C** ou **Layer D** para escolher o destino. Pesquise pelo nome ou categoria (Ctrl+F) e clique em um timbre ou pressione Enter na busca. As setas percorrem os resultados filtrados. A estrela de cada painel alterna o favorito desse som. **Favoritos** filtra a lista local. O número da lista começa em 001 e equivale ao índice do inventário mais um. OBOE 021 é FM e OBOE 054 é FMini-1.

Ative cada layer adicional pelo ícone de energia. Ajuste volume, oitava de −2 a +2, Cutoff e Reverb. Abaixo ficam os efeitos próprios do timbre, Release de piano e a rotação Leslie quando aplicáveis. No órgão, o botão em Lenta segue a posição do knob Leslie de 0% (lenta) até 100% (rápida). Rápida força a velocidade máxima em qualquer posição. Arraste, edite o número ou dê duplo clique para restaurar. O Master afeta a soma. A troca de timbre ou de ativação interrompe as notas do par correspondente (A/B ou C/D) com uma transição curta. Solte o pedal e toque novamente. Evite trocas no meio de notas sustentadas.

### MIDI Learn e Soft Takeover
Clique com o botão direito no knob, fader, Master, oitava, ativação ou rotação Leslie. Escolha **Learn MIDI CC** e mova o controle físico. A primeira mensagem associa o CC, sem pular para a posição física nos controles contínuos. Se aparecer Pickup, mova lentamente até alcançar ou cruzar o valor mostrado. A partir daí os movimentos controlam o parâmetro. Ao carregar uma performance ou alterar o valor pelo mouse, a proteção volta a atuar. Use CC absoluto de 0 a 119, exceto 1 e 64. Para CC nos botões, valores 0–63 desligam e 64–127 ligam.

Nos botões de ativação e rotação também há **Learn MIDI Note**. A primeira tecla associa, as próximas alternam o botão. Essa nota não toca timbre. O canal é global em Ajustes. Reaprender um CC ou nota transfere a associação. Use o menu contextual para consultar ou remover, Esc para cancelar. O botão MIDI Learn do topo continua disponível. O host deve encaminhar os CCs.

**Salvar** registra no mesmo arquivo os quatro timbres, controles, Master, canal, CCs e notas aprendidas. Escolha outro nome para manter mapas diferentes. No VST3, salve também o projeto da DAW. Presets da versão 1.0 abrem com C e D desligados. Guarde uma cópia antes de regravar na versão nova.

## Performances, backup e recuperação
Edite o nome no campo Performance e use **Salvar**. Escolha na lista para abrir. Um nome repetido substitui o arquivo e guarda a versão anterior em .bak. Carregar substitui o mapa atual pelo que foi salvo. Os favoritos são separados e compartilhados localmente. Com os aplicativos fechados, copie **%APPDATA%\Stage37 Desktop** (Performances, favoritos.txt e Stage37 Desktop.settings). Para recuperar uma versão, preserve o arquivo atual e renomeie uma cópia do backup para .stage37. Arquivos inválidos podem ser ignorados. Um estado inválido não deve substituir o atual.

## Usar na DAW
Se estiver usando o pacote portátil gerado localmente, com o host fechado, copie **a pasta inteira Stage37 Desktop.vst3** para uma pasta VST3 reconhecida pelo host. O caminho de sistema usual é `C:\Program Files\Common Files\VST3` e pode exigir administrador. Reescaneie e abra Stage37 Desktop como instrumento em uma pista MIDI com saída estéreo. Escolha áudio, buffer e MIDI no host. Para usar Numa ou Kontakt, abra cada instrumento em sua própria pista no mesmo host compatível. Controle os canais e a monitoração para evitar dobrar notas. Stage37 não é uma biblioteca NKI.

## Remover ou voltar de versão
Feche os programas. Retire o bundle completo da pasta de plugins e remova a pasta extraída. As configurações permanecem no AppData. Para rollback recoloque a cópia anterior do bundle, do EXE e do backup de configuração e reescaneie. Preserve uma cópia do projeto da DAW antes de trocar versões.

Veja BUILD.md e THIRD_PARTY_NOTICES.md no projeto. Use docs/HARDWARE_CHECKLIST.md antes do primeiro ensaio.
