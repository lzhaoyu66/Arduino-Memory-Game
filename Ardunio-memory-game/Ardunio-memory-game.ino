#include <LiquidCrystal.h>

const int LEDS[5] = {2, 3, 4, 5, 6};
const int BTNS[5] = {7, 8, 9, 10, 11};
const int MAX_LEVEL = 15;
const int START_LEN = 3;                       
const int MAX_LEN = MAX_LEVEL + START_LEN - 1; 

LiquidCrystal lcd(12, 13, A0, A1, A2, A3);     

int sequence[MAX_LEN];
int level = 1;
int highScore = 0;

int stepsThisLevel() {
  return level + START_LEN - 1;
}

void setup() {
  for (int i = 0; i < 5; i++) {
    pinMode(LEDS[i], OUTPUT);
    pinMode(BTNS[i], INPUT);        
  }
  lcd.begin(16, 2);
  randomSeed(analogRead(A5));
  newGame();
}

void newGame() {
  for (int i = 0; i < MAX_LEN; i++) sequence[i] = random(5);
  level = 1;
  lcd.clear();
  lcd.print("Memory Game");
  lcd.setCursor(0, 1);
  lcd.print("Get ready...");
  delay(1500);
}


int flashTime() {
  return map(level, 1, MAX_LEVEL, 600, 200);
}

void showStatus(const char* line2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Level ");
  lcd.print(level);
  lcd.print("/");
  lcd.print(MAX_LEVEL);
  lcd.setCursor(0, 1);
  lcd.print(line2);
}

void playSequence() {
  for (int i = 0; i < stepsThisLevel(); i++) {
    digitalWrite(LEDS[sequence[i]], HIGH);
    delay(flashTime());
    digitalWrite(LEDS[sequence[i]], LOW);
    delay(flashTime() / 2);
  }
}


int readButton(unsigned long timeoutMs) {
  unsigned long start = millis();
  while (millis() - start < timeoutMs) {
    for (int i = 0; i < 5; i++) {
      if (digitalRead(BTNS[i]) == HIGH) {
        delay(20);                              
        digitalWrite(LEDS[i], HIGH);            
        while (digitalRead(BTNS[i]) == HIGH);   
        digitalWrite(LEDS[i], LOW);
        delay(20);
        return i;
      }
    }
  }
  return -1;
}

void allBlink(int times) {
  for (int t = 0; t < times; t++) {
    for (int i = 0; i < 5; i++) digitalWrite(LEDS[i], HIGH);
    delay(200);
    for (int i = 0; i < 5; i++) digitalWrite(LEDS[i], LOW);
    delay(200);
  }
}

void loop() {
  showStatus("Watch...");
  delay(600);
  playSequence();

  showStatus("Your turn!");
  for (int i = 0; i < stepsThisLevel(); i++) {
    if (readButton(5000) != sequence[i]) {
      if (level - 1 > highScore) highScore = level - 1;
      lcd.clear();
      lcd.print("Game over!");
      lcd.setCursor(0, 1);
      lcd.print("Best: ");
      lcd.print(highScore);
      allBlink(3);
      delay(1000);
      newGame();
      return;
    }
  }

  if (level == MAX_LEVEL) {
    highScore = MAX_LEVEL;
    lcd.clear();
    lcd.print("YOU WIN!");
    lcd.setCursor(0, 1);
    lcd.print("All 15 levels!");
    allBlink(10);
    newGame();
  } else {
    level++;
  }
}
