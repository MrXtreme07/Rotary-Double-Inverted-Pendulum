// Motor control pins (L298N)
#define ENA_PWM 5
#define IN1 7
#define IN2 8

// Encoder pins (from Rhino motor)
#define ENCA 2
#define ENCB 3

volatile long encoderCount = 0;
int motorSpeed = 150; // PWM 0–255

void setup() {
  Serial.begin(9600);

  pinMode(ENA_PWM, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  
  pinMode(ENCA, INPUT_PULLUP);
  pinMode(ENCB, INPUT_PULLUP);

  // Interrupt for encoder channel A
  attachInterrupt(digitalPinToInterrupt(ENCA), encoderISR, RISING);

  // Run motor forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA_PWM, motorSpeed);

  Serial.println("Motor running...");
}

void loop() {
  static long lastCount = 0;
  static unsigned long lastTime = 0;

  if (millis() - lastTime >= 1000) { // every 1 sec
    long count = encoderCount;
    long delta = count - lastCount;
    lastCount = count;
    lastTime = millis();

    Serial.print("Encoder Count: ");
    Serial.print(count);
    Serial.print(" | Δcount/sec: ");
    Serial.println(delta);
  }
}

// Encoder interrupt service routine
void encoderISR() {
  int b = digitalRead(ENCB);
  if (b == HIGH) encoderCount++;
  else encoderCount--;
}
