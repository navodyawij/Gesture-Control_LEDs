// Control 5 LEDs using serial input (like robotic hand example)

char c;
bool stringCounterStart = false;
int stringCounter = 0;
String myRevivedString;
int stringLength = 6;

int led1, led2, led3, led4, led5;
int ledPins[] = {7, 8, 9, 10, 11}; // LED pins

void setup() {
  Serial.begin(9600);

  // Set all LED pins as OUTPUT
  for (int i = 0; i < 5; i++) {
    pinMode(ledPins[i], OUTPUT);
  }

  Serial.println("Send a command like $10101 to control LEDs.");
  Serial.println("Each digit controls one LED (1=ON, 0=OFF).");
}

void loop() {
  receiveData();

  // Update LEDs based on received values
  digitalWrite(ledPins[0], led1 ? HIGH : LOW);
  digitalWrite(ledPins[1], led2 ? HIGH : LOW);
  digitalWrite(ledPins[2], led3 ? HIGH : LOW);
  digitalWrite(ledPins[3], led4 ? HIGH : LOW);
  digitalWrite(ledPins[4], led5 ? HIGH : LOW);
}

void receiveData() {
  while (Serial.available()) {
    char c = Serial.read();

    if (c == '$') {
      stringCounterStart = true;
      myRevivedString = "";
      stringCounter = 0;
    }

    if (stringCounterStart) {
      if (stringCounter < stringLength) {
        myRevivedString += c;
        stringCounter++;
      }

      if (stringCounter >= stringLength) {
        stringCounter = 0;
        stringCounterStart = false;

        // Parse each digit for each LED
        led1 = myRevivedString.substring(1, 2).toInt();
        led2 = myRevivedString.substring(2, 3).toInt();
        led3 = myRevivedString.substring(3, 4).toInt();
        led4 = myRevivedString.substring(4, 5).toInt();
        led5 = myRevivedString.substring(5, 6).toInt();

        // Print received data for confirmation
        Serial.print("LED States: ");
        Serial.print(led1);
        Serial.print(" ");
        Serial.print(led2);
        Serial.print(" ");
        Serial.print(led3);
        Serial.print(" ");
        Serial.print(led4);
        Serial.print(" ");
        Serial.println(led5);
      }
    }
  }
}
