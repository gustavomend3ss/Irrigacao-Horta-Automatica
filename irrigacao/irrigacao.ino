#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// ==================================================
// CONFIGURACAO DOS COMPONENTES
// ==================================================

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo valvulaServo;

// ==================================================
// DEFINICAO DOS PINOS
// ==================================================

const int PINO_SENSOR = A0;
const int PINO_SERVO = 3;
const int PINO_LED_VERMELHO = 9;
const int PINO_LED_VERDE = 8;

// ==================================================
// CONFIGURACAO DO SERVO MOTOR
// ==================================================

const int ANGULO_FECHADO = 0;
const int ANGULO_ABERTO = 86;

// ==================================================
// CALIBRACAO DO SENSOR
// ==================================================

// Valores iniciais para simulacao.
// Ajustar experimentalmente para o sensor fisico.

const int VALOR_SOLO_SECO = 1023;
const int VALOR_SOLO_UMIDO = 0;

// ==================================================
// PARAMETROS DE IRRIGACAO
// ==================================================

const int LIMITE_INFERIOR = 45;
const int LIMITE_SUPERIOR = 80;

const int NUM_AMOSTRAS = 10;
const unsigned long INTERVALO_LEITURA = 1000;

// ==================================================
// VARIAVEIS DE CONTROLE
// ==================================================

int valorSensor = 0;
int umidadePercentual = 0;

bool statusBomba = false;

unsigned long ultimaLeitura = 0;

// ==================================================
// LEITURA DO SENSOR COM MEDIA ARITMETICA
// ==================================================

int lerSensor() {
    long soma = 0;

    for (int i = 0; i < NUM_AMOSTRAS; i++) {
        soma += analogRead(PINO_SENSOR);
        delay(5);
    }

    return soma / NUM_AMOSTRAS;
}

// ==================================================
// CONVERSAO DA LEITURA EM PORCENTAGEM
// ==================================================

int calcularUmidade(int leitura) {
    long percentual = map(
        leitura,
        VALOR_SOLO_SECO,
        VALOR_SOLO_UMIDO,
        0,
        100
    );

    return constrain(percentual, 0, 100);
}

// ==================================================
// ACIONAMENTO DO SERVO E DOS LEDS
// ==================================================

void atualizarSaidas() {
    if (statusBomba) {
        valvulaServo.write(ANGULO_ABERTO);

        digitalWrite(PINO_LED_VERMELHO, HIGH);
        digitalWrite(PINO_LED_VERDE, LOW);
    } else {
        valvulaServo.write(ANGULO_FECHADO);

        digitalWrite(PINO_LED_VERMELHO, LOW);
        digitalWrite(PINO_LED_VERDE, HIGH);
    }
}

// ==================================================
// CONTROLE DE IRRIGACAO COM DOIS LIMITES
// ==================================================

void controlarIrrigacao() {
    bool estadoAnterior = statusBomba;

    if (umidadePercentual < LIMITE_INFERIOR) {
        statusBomba = true;
    }
    else if (umidadePercentual >= LIMITE_SUPERIOR) {
        statusBomba = false;
    }

    // Atualiza o servo e os LEDs somente
    // quando houver alteracao de estado.
    if (statusBomba != estadoAnterior) {
        atualizarSaidas();
    }
}

// ==================================================
// ATUALIZACAO DO DISPLAY LCD
// ==================================================

void atualizarDisplay() {
    char linha[17];

    snprintf(
        linha,
        sizeof(linha),
        "Umidade: %3d%%   ",
        umidadePercentual
    );

    lcd.setCursor(0, 0);
    lcd.print(linha);

    lcd.setCursor(0, 1);

    if (statusBomba) {
        lcd.print("IRRIGANDO...    ");
    } else {
        lcd.print("SOLO ADEQUADO   ");
    }
}

// ==================================================
// MONITORAMENTO SERIAL
// ==================================================

void monitorarSistema() {
    Serial.print("Sensor: ");
    Serial.print(valorSensor);

    Serial.print(" | Umidade: ");
    Serial.print(umidadePercentual);
    Serial.print("%");

    Serial.print(" | Irrigacao: ");

    if (statusBomba) {
        Serial.println("ATIVADA");
    } else {
        Serial.println("DESATIVADA");
    }
}

// ==================================================
// INICIALIZACAO DO SISTEMA
// ==================================================

void setup() {
    Serial.begin(9600);

    pinMode(PINO_LED_VERMELHO, OUTPUT);
    pinMode(PINO_LED_VERDE, OUTPUT);

    valvulaServo.attach(PINO_SERVO);

    // Inicializacao com a valvula fechada.
    statusBomba = false;
    atualizarSaidas();

    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print("Sistema de");

    lcd.setCursor(0, 1);
    lcd.print("Irrigacao");

    delay(2000);
    lcd.clear();

    // Realiza a primeira leitura imediatamente.
    ultimaLeitura = millis() - INTERVALO_LEITURA;
}

// ==================================================
// LOOP PRINCIPAL
// ==================================================

void loop() {
    unsigned long tempoAtual = millis();

    if (tempoAtual - ultimaLeitura >= INTERVALO_LEITURA) {
        ultimaLeitura = tempoAtual;

        valorSensor = lerSensor();

        umidadePercentual = calcularUmidade(valorSensor);

        controlarIrrigacao();

        atualizarDisplay();

        monitorarSistema();
    }
}
