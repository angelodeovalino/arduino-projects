#include <Servo.h>

Servo servoCatraca;

// ===============================
// PINOS
// ===============================

// Botão
const int botao = 2;

// Servo
const int servoPin = 3;

// ===============================
// DISPLAY DAS DEZENAS
// ===============================

const int dezA = 4;
const int dezB = 5;
const int dezC = 6;
const int dezD = 7;
const int dezE = 8;
const int dezF = 9;
const int dezG = 10;

// ===============================
// DISPLAY DAS UNIDADES
// ===============================

const int uniA = 11;
const int uniB = 12;
const int uniC = 13;
const int uniD = A0;
const int uniE = A1;
const int uniF = A2;
const int uniG = A3;

// ===============================
// LEDs
// ===============================

const int ledVermelho = A4;
const int ledVerde = A5;

// ===============================
// CONTADOR
// ===============================

int contador = 0;

// ===============================
// ESTADO DA CATRACA
// ===============================

bool catracaAberta = false;

unsigned long tempoAbertura = 0;

const unsigned long tempoAberta = 5000;

// ===============================
// NÚMEROS
// A B C D E F G
// ===============================

const byte numeros[10][7] = {

  // 0
  {1, 1, 1, 1, 1, 1, 0},

  // 1
  {0, 1, 1, 0, 0, 0, 0},

  // 2
  {1, 1, 0, 1, 1, 0, 1},

  // 3
  {1, 1, 1, 1, 0, 0, 1},

  // 4
  {0, 1, 1, 0, 0, 1, 1},

  // 5
  {1, 0, 1, 1, 0, 1, 1},

  // 6
  {1, 0, 1, 1, 1, 1, 1},

  // 7
  {1, 1, 1, 0, 0, 0, 0},

  // 8
  {1, 1, 1, 1, 1, 1, 1},

  // 9
  {1, 1, 1, 1, 0, 1, 1}
};

// ===============================
// MOSTRA UM NÚMERO NO DISPLAY
// ===============================

void mostrarDezena(int numero) {

  digitalWrite(dezA, numeros[numero][0]);
  digitalWrite(dezB, numeros[numero][1]);
  digitalWrite(dezC, numeros[numero][2]);
  digitalWrite(dezD, numeros[numero][3]);
  digitalWrite(dezE, numeros[numero][4]);
  digitalWrite(dezF, numeros[numero][5]);
  digitalWrite(dezG, numeros[numero][6]);
}

void mostrarUnidade(int numero) {

  digitalWrite(uniA, numeros[numero][0]);
  digitalWrite(uniB, numeros[numero][1]);
  digitalWrite(uniC, numeros[numero][2]);
  digitalWrite(uniD, numeros[numero][3]);
  digitalWrite(uniE, numeros[numero][4]);
  digitalWrite(uniF, numeros[numero][5]);
  digitalWrite(uniG, numeros[numero][6]);
}

// ===============================
// MOSTRA O CONTADOR
// ===============================

void atualizarDisplay() {

  int dezenas = contador / 10;
  int unidades = contador % 10;

  mostrarDezena(dezenas);
  mostrarUnidade(unidades);
}

// ===============================
// SETUP
// ===============================

void setup() {

  // Botão
  pinMode(botao, INPUT_PULLUP);

  // Displays
  pinMode(dezA, OUTPUT);
  pinMode(dezB, OUTPUT);
  pinMode(dezC, OUTPUT);
  pinMode(dezD, OUTPUT);
  pinMode(dezE, OUTPUT);
  pinMode(dezF, OUTPUT);
  pinMode(dezG, OUTPUT);

  pinMode(uniA, OUTPUT);
  pinMode(uniB, OUTPUT);
  pinMode(uniC, OUTPUT);
  pinMode(uniD, OUTPUT);
  pinMode(uniE, OUTPUT);
  pinMode(uniF, OUTPUT);
  pinMode(uniG, OUTPUT);

  // LEDs
  pinMode(ledVermelho, OUTPUT);
  pinMode(ledVerde, OUTPUT);

  // Servo
  servoCatraca.attach(servoPin);

  // ===============================
  // ESTADO INICIAL
  // ===============================

  contador = 0;

  atualizarDisplay();

  // Catraca fechada
  servoCatraca.write(90);

  // LED vermelho ligado
  digitalWrite(ledVermelho, HIGH);
  digitalWrite(ledVerde, LOW);
}

// ===============================
// LOOP
// ===============================

void loop() {

  // ===============================
  // BOTÃO PRESSIONADO
  // ===============================

  if (digitalRead(botao) == LOW && !catracaAberta) {

    // Aumenta contador
    contador++;

    // Se chegar a 100, volta para 00
    if (contador > 99) {
      contador = 0;
    }

    // Atualiza displays
    atualizarDisplay();

    // Abre a catraca
    servoCatraca.write(0);

    // Troca LEDs
    digitalWrite(ledVermelho, LOW);
    digitalWrite(ledVerde, HIGH);

    // Marca que a catraca está aberta
    catracaAberta = true;

    // Guarda o momento em que abriu
    tempoAbertura = millis();

    // Pequeno debounce
    delay(200);
  }

  // ===============================
  // FECHAR A CATRACA
  // ===============================

  if (catracaAberta &&
      millis() - tempoAbertura >= tempoAberta) {

    // Fecha
    servoCatraca.write(90);

    // Troca LEDs
    digitalWrite(ledVermelho, HIGH);
    digitalWrite(ledVerde, LOW);

    // Marca como fechada
    catracaAberta = false;
  }
}