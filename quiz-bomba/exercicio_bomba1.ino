const int pinoBuzzer = 8;
const int ledVerde   = 11;
const int ledAmarelo = 12;
const int ledVermelho= 13;

const int botaoStart = 2; // Inicia a rodada geral
const int botaoPassa = 3; // Reseta a contagem e passa pro próximo!

bool jogoAtivo = false;
unsigned long tempoInicioTurno = 0;
unsigned long duracaoTurno = 0;
unsigned long ultimoBipe = 0;
int intervaloBipe = 700;

// Configuração do tempo de cada aluno (mínimo e máximo em milissegundos)
const unsigned long TEMPO_MIN = 12000; // 12 segundos
const unsigned long TEMPO_MAX = 25000; // 25 segundos

void setup() {
  pinMode(pinoBuzzer, OUTPUT);
  pinMode(ledVerde, OUTPUT);
  pinMode(ledAmarelo, OUTPUT);
  pinMode(ledVermelho, OUTPUT);

  pinMode(botaoStart, INPUT_PULLUP);
  pinMode(botaoPassa, INPUT_PULLUP);

  // Ruído analógico para gerar números aleatórios imprevisíveis
  randomSeed(analogRead(A0));
  desligarTudo();
}

void desligarTudo() {
  digitalWrite(pinoBuzzer, LOW);
  digitalWrite(ledVerde, LOW);
  digitalWrite(ledAmarelo, LOW);
  digitalWrite(ledVermelho, LOW);
}

void bipeCurto(int duracaoMs) {
  digitalWrite(pinoBuzzer, HIGH);
  delay(duracaoMs);
  digitalWrite(pinoBuzzer, LOW);
}

// Reinicia o tempo do zero com uma nova duração surpresa
void resetarContagem() {
  duracaoTurno = random(TEMPO_MIN, TEMPO_MAX);
  tempoInicioTurno = millis();
  ultimoBipe = millis();
  intervaloBipe = 700;

  // Feedback sonoro rápido de "vez passada"
  bipeCurto(50);
  delay(60);
  bipeCurto(50);
}

void animacaoExplosao() {
  // Apito longo contínuo e LEDs piscando freneticamente
  digitalWrite(pinoBuzzer, HIGH);
  for (int i = 0; i < 20; i++) {
    digitalWrite(ledVerde, HIGH);
    digitalWrite(ledAmarelo, HIGH);
    digitalWrite(ledVermelho, HIGH);
    delay(70);
    digitalWrite(ledVerde, LOW);
    digitalWrite(ledAmarelo, LOW);
    digitalWrite(ledVermelho, LOW);
    delay(70);
  }
  digitalWrite(pinoBuzzer, LOW);
}

void loop() {
  // 1. INICIAR O JOGO (Botão 1)
  if (digitalRead(botaoStart) == LOW && !jogoAtivo) {
    delay(200); // Debounce
    resetarContagem();
    jogoAtivo = true;
  }

  // 2. DURANTE O JOGO
  if (jogoAtivo) {
    // SE APERTAR O BOTÃO DE PASSAR: Reseta a contagem para o próximo!
    if (digitalRead(botaoPassa) == LOW) {
      resetarContagem();
      delay(250); // Evita múltiplos acionamentos no mesmo toque
    }

    unsigned long tempoDecorrido = millis() - tempoInicioTurno;

    // Fases de tensão visual e sonora
    if (tempoDecorrido < (duracaoTurno * 0.50)) {
      // Fase 1: Verde (Tranquilo)
      digitalWrite(ledVerde, HIGH);
      digitalWrite(ledAmarelo, LOW);
      digitalWrite(ledVermelho, LOW);
      intervaloBipe = 700;
    } 
    else if (tempoDecorrido < (duracaoTurno * 0.80)) {
      // Fase 2: Amarelo (Acelerando)
      digitalWrite(ledVerde, LOW);
      digitalWrite(ledAmarelo, HIGH);
      digitalWrite(ledVermelho, LOW);
      intervaloBipe = 350;
    } 
    else {
      // Fase 3: Vermelho (Pânico final!)
      digitalWrite(ledVerde, LOW);
      digitalWrite(ledAmarelo, LOW);
      digitalWrite(ledVermelho, HIGH);
      intervaloBipe = 120;
    }

    // Emite os bipes rítmicos do relógio sem travar o código
    if (millis() - ultimoBipe >= intervaloBipe) {
      bipeCurto(30);
      ultimoBipe = millis();
    }

    // SE O TEMPO ESGOTAR: A bomba explode na mão do aluno!
    if (tempoDecorrido >= duracaoTurno) {
      animacaoExplosao();
      desligarTudo();
      jogoAtivo = false; // Finaliza até apertarem o botão Start de novo
    }
  }
}