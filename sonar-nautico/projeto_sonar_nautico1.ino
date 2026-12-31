
#include <Servo.h>

Servo motor;

const int trigPin = 10;
const int echoPin = 11;
const int buzzer = 6;

long duracao;
int distancia;

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzer, OUTPUT);

  motor.attach(9);

  motor.write(90);
  delay(1000);

  Serial.println("ANGULO,DISTANCIA");
}

int medirDistancia() {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duracao = pulseIn(echoPin, HIGH, 25000);

  if (duracao == 0) {
    return 0;
  }

  int d = duracao * 0.0343 / 2;

  return d;
}

void loop() {

  // Movimento de ida
  for (int angulo = 15; angulo <= 165; angulo += 3) {

    motor.write(angulo);
    delay(40);

    distancia = medirDistancia();

    Serial.print(angulo);
    Serial.print(",");
    Serial.println(distancia);

    if (distancia > 0 && distancia < 30) {
      tone(buzzer, 1000, 50);
    }

    delay(20);
  }

  // Movimento de volta
  for (int angulo = 165; angulo >= 15; angulo -= 3) {

    motor.write(angulo);
    delay(40);

    distancia = medirDistancia();

    Serial.print(angulo);
    Serial.print(",");
    Serial.println(distancia);

    if (distancia > 0 && distancia < 30) {
      tone(buzzer, 1000, 50);
    }

    delay(20);
  }
}
