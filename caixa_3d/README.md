# Caixa v6 (70 × 69 × 40 mm), para ABS

**v6 (atual):** revisão da v5 depois da primeira caixa impressa. Arquivos `caixa_alerta_*_v6.stl` e `caixa_alerta_mesa_completa_v6.stl` (as 4 peças numa mesa só).

| Problema na caixa v5 impressa | Mudança na v6 |
|---|---|
| Rasgos de ventilação das laterais cheios de fiapos | Laterais lisas, só com o rasgo do USB-C. A ventilação de trás da câmara do sensor passou para a tampa: 18 furos Ø3,0 que imprimem limpos com a tampa deitada |
| Trilhos da tampa e paredes frágeis | Tampa de 3,0 mm (era 2,4), trilhos com parede de 3,0 mm (era 2,0), abas de 2,0 mm (eram 1,2) e reforço em rampa na base de cada trilho. Ressalto de centralização de 2,0 × 2,0 mm (era 1,6 × 1,5) |
| LED um pouco folgado | Garganta do funil Ø5,8 (era 6,0) |
| AHT20 difícil de colocar (deslizava de lado lá no fundo) | O AHT20 entra **por trás, como uma gaveta**: fica de lado, com a borda dos pinos virada para a tampa, e é empurrado até o batente da frente. Um trilho no piso e outro embaixo da divisória seguram as bordas (rasgo de 2,0 mm). Peça de teste: `teste_aht_gaveta_v6.stl` |

<p align="center"><img src="imagens/caixa_v6_aht_gaveta.png" width="640" alt="Cortes da câmara do sensor mostrando o AHT20 de lado entre os dois trilhos e entrando por trás"></p>

Os encaixes aprovados ficaram iguais: PIR, botão, buzzer, AHT20, USB-C e a folga da placa nos trilhos.

No fatiador, use **7 perímetros**: as paredes de 3 mm saem maciças, sem preenchimento por dentro, e a face de fora fica lisa.

---

## Caixa v5

<p align="center">
  <img src="imagens/caixa_v5_frente.png" width="300" alt="Caixa v5 vista de frente, com o painel preto e o anel de luz">
  <img src="imagens/caixa_v5_por_dentro.png" width="300" alt="Caixa v5 aberta por trás, mostrando os encaixes internos">
  <img src="imagens/caixa_v5_tampa_trilhos.png" width="300" alt="Tampa da v5 com os trilhos e a placa de circuito entrando pela direita">
</p>

Mesmo tamanho e mesma aparência da v4. A v4b foi desenhada para PETG/Tritan e, impressa em ABS, teve detalhes finos falhando, paredes rachando, suportes difíceis de tirar e encaixes apertados. A v5 foi refeita para o ABS.

## O que mudou da v4b para a v5

| Problema na v4b | Mudança na v5 |
|---|---|
| Suporte difícil de tirar na frente | A frente agora é lisa e fica inteira na mesa. O painel preto é colado por cima, alinhado pelos furos. O copo de luz virou um funil a 45° (o fundo plano era uma ponte de 25 mm). |
| Paredes frágeis, rachando | Paredes de 3,0 mm (eram 2,4), divisória de 2,4 mm, bossas dos parafusos mais grossas |
| Detalhes finos falhando | Sem presilhas de 1,3 mm nem nervuras de aperto. Furos de ventilação Ø2,8 (eram Ø2,2), furos do buzzer Ø2,4 (eram Ø1,8), pele do anel de luz de 0,8 mm (era 0,6) |
| Furos externos apertados | PIR Ø12,8 (era 12,4 com nervuras), LED Ø6,0 com a aba parando na garganta do funil (era 5,2), botão 12,4 mm (era 10,5), USB-C 8 × 13,5 mm (era 7 × 12,5) |
| Placa e presilhas apertadas | A placa de circuito desliza em dois trilhos na tampa, com 0,4 mm de folga. Ela desceu 1 mm, porque na v4b o canto encostava numa bossa. |
| Tampa apertada | Ressalto de centralização com 0,4 mm de folga, furos dos parafusos Ø3,6 (eram 3,4) e furos guia Ø2,8 para M3 autoatarraxante em ABS (eram 2,5). As bossas ficam presas ao canto por uma aba maciça. |
| AHT20 e buzzer | Rasgo do AHT20 de 2,0 mm (era 1,9). Copo do buzzer liso, Ø12,3 (era com nervuras de aperto) |

Os tamanhos dos furos e encaixes vêm da peça de teste completa (`teste_encaixes_completo.stl`), impressa em ABS no IFAL: em cada linha ficou o menor tamanho que entrou sem forçar.

| Encaixe | Tamanho escolhido |
|---|---|
| LED | Ø6,0 |
| lente do PIR | Ø12,8 |
| botão | 12,4 |
| copo do buzzer | Ø12,3 |
| rasgo do AHT20 | 2,0 |
| rasgo do USB-C | 8 × 13,5 |
| trilho da placa | 2,0 (a placa deslizou em todos) |
| furo guia da bossa | Ø2,8 (ainda sem teste com parafuso) |

O que ficar folgado leva uma gota de cola quente: lente do PIR, buzzer, LED. O botão também leva uma gota atrás, na guia: como a capa tem o mesmo tamanho do corpo, só a travessa de trás segura o botão.

## Arquivos

- `imprimir/`: STL já deitados na posição de impressão.
  - `caixa_alerta_corpo_v5.stl`, `caixa_alerta_tampa_v5.stl`: em ABS claro.
  - `caixa_alerta_painel_v5.stl`, `caixa_alerta_disco_v5.stl`: em ABS preto.
  - `teste_encaixes_v5.stl`: peça de teste rápida com os furos e rasgos da caixa.
- `codigo/`: scripts que geram as peças (`caixa_v5.py`, `bercos_v5.py`, `teste_encaixes_v5.py`). `caixa_v5.py` também confere as colisões entre a caixa, a tampa, a placa, o ESP32 e o plugue USB.
- `antigas/v4b/`: a versão anterior.

## Antes de tudo: imprima o teste

`teste_encaixes_v5.stl` leva uns 20 minutos. Confira nele:
- a lente do PIR, o LED e a capa do botão entram nos furos
- o buzzer entra no copo
- a placa de circuito desliza no trilho
- a placa do AHT20 entra no rasgo

Se tudo entrar, imprima a caixa. Se algo ficar apertado, me diga quanto, que eu ajusto a folga.

## Como imprimir em ABS

| Item | Valor |
|---|---|
| Orientação | corpo **de frente para a mesa**; tampa com a **face de fora na mesa**; painel e disco deitados |
| Suporte | **nenhum** |
| Mesa | 100–110 °C, com cola ou spray de fixação |
| Bico | 240–250 °C |
| Ventoinha | desligada (no máximo 15% só nas pontes) |
| Aderência | **brim** de 5 a 8 mm no corpo e na tampa |
| Camada | 0,2 mm |
| Perímetros | 4 (as paredes de 3 mm saem quase maciças) |
| Preenchimento | 30%, giroide |
| Ambiente | porta ou tampa da impressora fechada e longe de ventilador ou ar-condicionado. Corrente de ar é a principal causa de racha e empeno no ABS. |

Deixe a peça esfriar na mesa antes de tirar.

## Montagem

1. **Painel preto e disco:** cole na frente. Para alinhar, encaixe a lente do PIR e a capa do botão nos furos antes de a cola secar.
2. **LED:** empurre por trás até o fundo do funil, com a perna mais longa para baixo.
3. **Botão:** encaixe na guia, com as pernas para trás.
4. **Buzzer:** empurre no copo até encostar na parede.
5. **PIR:** empurre a lente pelo furo até a aba encostar.
6. **AHT20 (com os fios soldados):** ponha em pé na área livre à esquerda do trilho e deslize para a direita até o batente. Passe os fios pela abertura da divisória.
7. **Placa de circuito na tampa:** deslize a placa nos trilhos **entrando pela direita** (lado do USB-C) até o batente da esquerda. Com a tampa fechada, a parede do corpo segura a placa.
8. **Fechar:** use 4 parafusos M3 × 10 a 12, autoatarraxantes, de **cabeça panela**.
9. **Pés:** cole 4 pés de silicone adesivos embaixo, se quiser.
