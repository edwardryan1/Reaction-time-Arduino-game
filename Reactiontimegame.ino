
const int ledPins[3] = {2, 3, 4};   
const int buttonPins[3] = {5, 6, 7};
const int startButton = 8;
const int buzzerPin = 9;

unsigned long startTime = 0;
unsigned long reactionTime = 0;

enum GameState { WAITING, CYCLING, READY, RESULT };
GameState state = WAITING;

int direction = 1;       
int currentLED = 0;    
int targetLED = -1;      
unsigned long lastChange = 0;
unsigned long cycleStart = 0;

void setup() {
  Serial.begin(9600);

  for (int i = 0; i < 3; i++) {
    pinMode(ledPins[i], OUTPUT);
    pinMode(buttonPins[i], INPUT_PULLUP); 
  }
  pinMode(startButton, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);

  Serial.println("=== Multi-LED Reflex Trainer ===");
  Serial.println("Press START button to begin...");
}

void loop() {
  // 🌟 GLOBAL RESET HANDLER 🌟
  if (digitalRead(startButton) == HIGH) {
    delay(200); // debounce
    resetGame();
  }

  // ---- WAITING ----
  if (state == WAITING) {
    // Waiting for start (handled by global reset)
  }

  // ---- CYCLING ----
  else if (state == CYCLING) {
    unsigned long now = millis();

    if (now - lastChange > 150) {  // LED speed
      lastChange = now;

      // turn off current LED
      digitalWrite(ledPins[currentLED], LOW);

      // move in ping-pong pattern
      currentLED += direction;
      if (currentLED == 2 || currentLED == 0) direction *= -1;

      // turn on new LED
      digitalWrite(ledPins[currentLED], HIGH);
    }

    // after 5–7 seconds, freeze a random LED
    if (now - cycleStart > (5000 + random(0, 2000))) {
      for (int i = 0; i < 3; i++) digitalWrite(ledPins[i], LOW);
      digitalWrite(ledPins[targetLED], HIGH);

      startTime = millis();
      Serial.print("GO! Press button for LED ");
      Serial.println(targetLED + 1);

      state = READY;
    }
  }

  // ---- READY ----
  else if (state == READY) {
    for (int i = 0; i < 3; i++) {
      if (digitalRead(buttonPins[i]) == HIGH) { // button pressed
        delay(50); // debounce
        reactionTime = millis() - startTime;
        float reactionSec = reactionTime / 1000.0;

        if (i == targetLED) {
          Serial.print("✅ Correct! Reaction time: ");
          Serial.print(reactionSec, 3);
          Serial.println(" s");

          // ✅ Buzzer feedback: short high beep
          tone(buzzerPin, 1000, 200); // 1 kHz tone for 200 ms
        } else {
          Serial.println("❌ Wrong button!");

          // ❌ Buzzer feedback: short low buzz
          tone(buzzerPin, 300, 300);  // 300 Hz tone for 300 ms
        }

        // Turn off LEDs
        for (int j = 0; j < 3; j++) digitalWrite(ledPins[j], LOW);

        // Wait for restart
        Serial.println("Press START to play again...");
        state = RESULT;
        break;
      }
    }
  }

  // ---- RESULT ----
  else if (state == RESULT) {
    // Just waiting for Start to be pressed again (handled globally)
  }
}

// --- FUNCTION: RESET GAME ---
void resetGame() {
  // Turn off all LEDs
  for (int i = 0; i < 3; i++) digitalWrite(ledPins[i], LOW);
  noTone(buzzerPin); // ensure buzzer is silent

  // Reinitialize variables
  lastChange = millis();
  cycleStart = millis();
  direction = 1;
  currentLED = 0;
  targetLED = random(0, 3);

  // Display restart message
  Serial.println("\n🔄 Game Restarted!");
  Serial.println("Get ready...");

  // Start fresh ping-pong cycle
  state = CYCLING;
}
