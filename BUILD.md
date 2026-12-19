# Atualização 1.1.0
Use ./build.ps1 build11 e ./pack.ps1 build11. Os comandos da 1.0 abaixo também servem trocando a pasta. Execute tests/four.py dist com Python para o teste das quatro partes no VST3. O teste de menu dentro de checks.exe injeta eventos de botão direito pelo peer JUCE. Evite executar testes de GUI com uma sessão de palco aberta.

A e B usam o primeiro Engine, C e D o segundo. Os quatro layers podem soar juntos. A soma dos pares tem proteção acima de 0,86. Preset, ativação e efeitos são independentes. C e D começam com STRINGS e RHODES desligados. São 38 parâmetros do instrumento. O XML v2 mantém os IDs anteriores, acrescenta C e D e guarda em cada atributo _cc o valor -1 para livre, 0–119 para CC e 128 + número para nota. O leitor v1 usa defaults para os campos novos. Canal e mapa são restaurados também na carga de performances. Os botões de ativação e Leslie aceitam notas. Soft Takeover está sempre ativo nos controles de valor.

## Base técnica da versão anterior
# Reproduzir no Windows x64
Ambiente usado com PowerShell 7, Git 2.56, Node 24.21.0, Visual Studio Community 2026 com MSVC x64 19.52.37032 e Windows SDK 10.0.26100.0. Use a carga de trabalho C++ desktop e a ferramenta vswhere. CMake 4.5.1 e Ninja 1.13.2 foram usados a partir de deps/tools. Python 3.12.14 nos testes adicionais. Não é preciso instalar nada globalmente pelo script.

## Árvore nova
Em um terminal PowerShell na raiz dos fontes, use as versões abaixo. O primeiro preparo requer internet. fetch.ps1 obtém apenas as dependências fixadas e verifica revisões ou SHA-256. Com o cache preenchido, build e execução são locais. O build usa por padrão os headers ASIO em deps/asio/ASIOSDK/common. Para omitir ASIO passe -Asio '' numa pasta de build nova.

```powershell
./fetch.ps1
python -m pip install --target deps/tools cmake==4.5.1 ninja==1.13.2
python -m pip install --target deps/host pedalboard==0.9.26 numpy==2.3.5 Pillow==13.0.0
./build.ps1 buildRelease
./pack.ps1 buildRelease
deps/tools/cmake/data/bin/ctest.exe --test-dir buildRelease -V --output-on-failure
./tests/validate.ps1 buildRelease
buildRelease/checks.exe --device
$env:PYTHONPATH="$PWD/deps/host"
python tests/metrics.py
python tests/host.py dist
node tests/refs.cjs
python tests/vst_all.py dist
python tests/capture.py dist standalone
python tests/capture.py dist
```

No Windows, use o caminho do Python real se o alias da Store estiver ativo. Os testes de captura abrem e fecham a instância criada para o teste. O de dispositivo abre a saída padrão compartilhada duas vezes e zera o áudio enviado. Não execute durante apresentações. Verifique o código de retorno de cada comando. Algumas versões do Pedalboard no Windows precisam do módulo interno x86_64-win para carregar. O pluginval recebe o bundle inteiro.

O build gera os dados com node catalog.cjs ao configurar pela primeira vez. Para regenerar após alterações, execute o comando novamente e compile numa pasta nova. Use ./clean.ps1 com a pasta buildFresh ausente para copiar os fontes para uma árvore nova, vincular apenas deps e upstream via junctions locais e executar build, pacote, CTest, dispositivo e pluginval. O resultado fica em buildFresh/dist e os registros em buildFresh/docs. Evite limpeza recursiva que siga junctions. O gerador verifica o SHA do WASM, a disposição de w_render e bank-lock.json. Atualizar a origem exige nova auditoria.

## Arquitetura
- catalog.cjs usa a mesma ordem de docs/app.js, Banco.library e PALCO_EXTRAS do commit fixado. Os nomes originais podem se repetir. O índice zero-based fixado pelo manifesto identifica o timbre, além de categoria, nome e hash. Os 66 patches filtrados do FMini ficam fora. PLB1 v1 little-endian, oito slots de 48 bytes após 16 bytes de cabeçalho. Não há checksum interno. O gerador valida bytes, tamanhos, offsets, zonas, modos, ataques, loops e SHA-256. O pool de 575120 bytes é embutido. O áudio copia descritores para os slots 0 e 1 e não carrega arquivos.
- palco.c possui muitos globais estáticos, inclusive vozes e efeitos nos engines incluídos. O binário original docs/motor_wasm.js já os encapsula em memória linear. WABT exporta a função 51 já chamada quatro vezes pelo wrapper 7, traduz para C e o MSVC gera código x64. Não há JIT. Cada processador possui dois contextos privados pré-alocados. Normalmente A/B usam o mesmo mixer original. Dois pianos, Rhodes ou órgãos usam contextos separados para preservar independência de release, modelo ou Leslie. Na soma separada reaplicamos a curva de segurança de palco.c acima de 0,86. O Master linear precede a proteção final em ±1.
- Volume de layer quadrático como em app.js, defaults 85 e 60, B desligado, PAD no B. Cutoff 50, reverb 30 com exceções do catálogo, efeito por FXD, release 25, oitava ±2. O botão de troca aplica defaults do timbre. Automação direta do índice pelo host mantém os outros parâmetros. ID estável por layer, versão de estado 1. Trocas restauram snapshot pré-alocado do motor, mantêm bend, modulação e pedal e fazem transição de 128 frames de saída a partir do último valor. A cauda é interrompida nos dois layers.
- MIDI é consumido em ordem de timestamp e afeta o próximo bloco interno de 32 frames. Jitter de quantização inferior a um bloco interno em reprodução normal. O limiter upstream retarda 32 frames. Conversor sinc Blackman de 48 taps, 512 fases e histórico circular, bypass a 44,1 kHz. Latência informada ao host é round((32 + 24 quando há conversão) × taxa / 44100). CC123 solta as teclas com pedal respeitado. CC120 e Panic restauram o estado silencioso. Nenhuma promessa de polifonia fixa. O motor aplica limites por família e roubo de vozes.
- getStateInformation guarda parâmetros e Learn. O estado do host é autossuficiente. Performances restauram som e mix. Preferências e performances locais usam substituição de arquivo via JUCE fora do áudio. Configuração do hardware fica a cargo do wrapper standalone ou do host.

## Instalador 1.1.0
A partir de um clone Git limpo na revisão da versão, com os pré-requisitos acima, execute ./release.ps1. NSIS 3.11 é obtido por hash e usado com zlib. O CRT é estático. O teste silencioso em pasta temporária não cria atalhos ou registros de desinstalação. A instalação interativa cria ambos para o usuário atual. O instalador entrega apenas o standalone. Para o VST3 use o bundle da pasta dist após o build.

O pacote Stage37-Source.tar.gz inclui fontes correspondentes e saídas intermediárias. Para recompilar a partir dele, extraia WABT 1.0.42 Windows x64 (URL e SHA-256 em fetch.ps1) em deps substituindo os arquivos equivalentes para obter os executáveis de geração. Execute ./build.ps1 buildSetup e ./pack.ps1 buildSetup sem executar fetch.ps1, pois os fontes já estão presentes sem metadados Git. O wrapper original pode ser reconstruído com a linha wasm32 de upstream/montar.sh, usando os fontes C fornecidos. Para gerar o instalador a partir do pacote use o Licencas.txt fornecido em dist, e makensis /INPUTCHARSET UTF8 installer/Stage37.nsi a partir da raiz.
