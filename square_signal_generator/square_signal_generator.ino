int signal_pin = 9;
int potentiometer = A0;
int S1 = 2;
int H1 = 7;
bool active = false;
bool debug = false;

unsigned long previous_switch_time = millis();

void setup() {
  if (debug == true) {
    Serial.begin(9600);
  }

  pinMode(signal_pin, OUTPUT);
  pinMode(potentiometer, INPUT);
  pinMode(S1, INPUT);
  pinMode(H1, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(S1), S1_pressed, RISING);
}

void loop() {

  if (active) {
    int potentiometer_value = analogRead(potentiometer);
    int Hz = map(potentiometer_value, 0, 1023, 1, 300);

    float switch_delay = (1000 / Hz / 2);
    
    if (debug == true) {
      Serial.print("potentiometer reading: ");
      Serial.print(potentiometer_value);
      Serial.print("  Hz: ");
      Serial.println(Hz);
      Serial.print("time between states: ");
      Serial.print(switch_delay);
      Serial.print("  time since last switch: ");
      Serial.println(millis() - previous_switch_time);
    }

    if ((millis() - previous_switch_time) > switch_delay) {
      previous_switch_time = millis();
      switch_output();
    }
  }
}

void switch_output() {
  int current_state = digitalRead(signal_pin);
  current_state == 1 ? digitalWrite(signal_pin, LOW) : digitalWrite(signal_pin, HIGH);
}

void S1_pressed() {
  digitalWrite(signal_pin, LOW);
  active == true ? active = false : active = true;
  active == true ? digitalWrite(H1, HIGH) : digitalWrite(H1, LOW);
}
