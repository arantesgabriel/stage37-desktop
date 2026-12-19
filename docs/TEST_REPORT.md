# Stage37 Desktop 1.1.0 • revisão visual
A composição principal da página 12 do arquivo aprovado foi consultada com OpenPencil 0.18.0. Aplicada a opção A. Sem alteração da síntese, dos 168 timbres, dos IDs de automação ou do XML v2. Chakra Petch em três pesos, embarcada no binário. Para evitar perder o último movimento durante a atualização periódica da tela, o editor confirma o valor do slider antes de encerrar o gesto.

![Editor no host](vst3.png)

## Verificação Windows x64
- CMake Release MSVC, standalone e VST3 abertos a 1120 × 720 e 900 × 600. A moldura do standalone é adicional, gerida pelo JUCE. No host, a moldura pertence ao host. O seletor mede 44 em uma faixa de 69 px, margens 13/12 por alinhamento a pixels inteiros. Na largura mínima o ícone auxiliar de MIDI Learn cede espaço ao rótulo. Os valores dos knobs usam 10,5 px nominais. Os medidores refletem a saída, inclusive em silêncio.
- Foram corrigidos espaço da marca, lupa, último valor do arraste e o tempo de inicialização da janela no teste de entrada. Quatro execuções consecutivas de checks.exe com STAGE_UI_ONLY=1 passaram. Pelos eventos JUCE do editor compartilhado, verificamos A–D, biblioteca, navegação de timbre, energia, oitavas, volume, knobs, menus MIDI Learn, Panic e gravação de uma performance temporária com CC seguida de leitura. Os cliques são exercitados no harness. As capturas dos dois formatos usam janelas reais.
- CTest 2/2, 168 renders de referência e 4032 casos de nota/velocidade. Stress offline de 600 s a 48 kHz/256 frames. Média 272,845 µs e máximo 3393,9 µs, zero acima dos 5333 µs. Pico 0,946569.
- pluginval 1.0.3 nível 5, exit 0. Validador externo da Steinberg não configurado. Pedalboard 0.9.26 confirmou a contribuição de cada layer e restauração de estado em nova instância. Nenhuma inferência de latência ou estabilidade no notebook do músico. Veja [checklist](HARDWARE_CHECKLIST.md).

[Visor ativo](layer-active.png) · [Cabeçalho](header.png) · [Tamanho mínimo](vst3-min.png)
