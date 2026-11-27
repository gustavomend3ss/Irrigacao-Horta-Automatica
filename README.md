# Irrigação Horta Automática

Irrigador automático do solo com Arduino Uno. O sistema mede a umidade do solo de um vaso e, quando o solo seca, gira um servo que abre uma garra e libera a água de uma garrafa.

Projeto da disciplina Engenharia de Sistemas Embarcados (Engenharia de Computação, FAINOR, 2026.2).

Equipe: Artur Gondim, Daniel Soares Oliveira, Gustavo Mendes, Matheus Caires e Rauan Brandão.

## Como funciona

A cada 1 segundo o Arduino:

1. lê o sensor 10 vezes e tira a média;
2. converte a leitura (0 a 1023) em umidade de 0 a 100 %;
3. decide com histerese: **abre abaixo de 45 %** e **fecha a partir de 80 %**; entre os dois valores, mantém o estado;
4. atualiza o servo e os LEDs (só quando o estado muda), o LCD e o Monitor Serial.

## Componentes

- Arduino Uno
- Sensor de umidade do solo resistivo com módulo LM393
- Micro servo SG90
- Display LCD 16x2 com módulo I²C (endereço 0x27)
- LED verde e LED vermelho, com resistores de 220 Ω
- Bateria de 9 V com chave liga/desliga

## Ligações

| Pino do Arduino | Ligado a |
|---|---|
| A0 | Saída AO do sensor |
| D3 | Sinal do servo |
| D8 | LED verde (solo adequado) |
| D9 | LED vermelho (irrigando) |
| A4 / A5 | SDA / SCL do LCD |
| 5V / GND | Alimentação do sensor, do LCD e do servo |
| VIN | Bateria de 9 V, pela chave |

## Como usar

1. Instale o [Arduino IDE](https://www.arduino.cc/en/software) (testado na 2.3.10, pacote Arduino AVR Boards 1.8.7).
2. Pelo Gerenciador de bibliotecas, instale **Servo** (1.3.0) e **LiquidCrystal I2C**, de Frank de Brabander (1.1.2).
3. Abra `irrigacao/irrigacao.ino`, selecione a placa **Arduino Uno** e a porta, e clique em **Carregar**.
4. Abra o Monitor Serial em **9600 bauds**. A cada segundo aparece uma linha como:

```
Sensor: 573 | Umidade: 43% | Irrigacao: ATIVADA
```

## Calibração

Os valores `VALOR_SOLO_SECO` (1023) e `VALOR_SOLO_UMIDO` (0) são o ponto de partida. Para ajustar ao seu sensor, anote o valor de `Sensor` no Monitor Serial com a sonda seca e depois com ela dentro da água, e troque as duas constantes no início do código. Os limites de 45 % e 80 % e o ângulo de abertura do servo (86°) também ficam no início do arquivo.

## Problemas comuns

| Sintoma | O que fazer |
|---|---|
| LCD aceso sem texto | Trocar o endereço `0x27` por `0x3F` ou ajustar o contraste no módulo |
| Servo treme ou a placa reinicia | Trocar a bateria ou usar uma fonte |
| Caracteres estranhos no Monitor Serial | Conferir a velocidade de 9600 bauds |
