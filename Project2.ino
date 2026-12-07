/*
 * Simon Says - Arduino Memory Game
 * COMP 120 - Project 2
 * Adrian Lis and Eric Lis
 *
 * A memory game using two LEDs, two pushbuttons,
 * and a piezo speaker with 20 levels of difficulty.
 */
const int LEFT_LED_PIN = 12;
const int RIGHT_LED_PIN = 11;
const int LEFT_BUTTON_PIN = 7;
const int RIGHT_BUTTON_PIN = 6;
const int SPEAKER_PIN = 8;

const int LEFT = 0;
const int RIGHT = 1;
const int NO_PRESS = -1;

const int MAX_LEVEL = 20;
const int LIGHT_TIME = 250;
const int TIMEOUT = 3000;
const int DEBOUNCE_TIME = 50;

void play_note(int frequency, int duration) {
  tone(SPEAKER_PIN, frequency, duration);
  delay(duration + 20);
}

void play_intro_tune() {
  play_note(523, 150);
  play_note(659, 150);
  play_note(784, 150);
  play_note(1047, 300);
}

void play_success_sound() {
  play_note(784, 150);
  play_note(1047, 250);
}

void play_error_sound() {
  play_note(150, 500);
}

void play_game_over_tune() {
  play_note(1047, 150);
  play_note(784, 150);
  play_note(659, 150);
  play_note(523, 400);
}

char letter_of(int light) {
  if (light == LEFT) {
    return 'L';
  }
  return 'R';
}

void show_light(int light) {
  int pin = RIGHT_LED_PIN;
  if (light == LEFT) {
    pin = LEFT_LED_PIN;
  }
  digitalWrite(pin, HIGH);
  delay(LIGHT_TIME);
  digitalWrite(pin, LOW);
  delay(LIGHT_TIME);
}

void show_sequence(int sequence[], int length) {
  Serial.print("LED sequence: ");
  for (int i = 0; i < length; i++) {
    Serial.print(letter_of(sequence[i]));
    show_light(sequence[i]);
  }
  Serial.println();
}

int get_button() {
  unsigned long start_time = millis();
  while (millis() - start_time < TIMEOUT) {
    if (digitalRead(LEFT_BUTTON_PIN) == HIGH) {
      while (digitalRead(LEFT_BUTTON_PIN) == HIGH) { }
      delay(DEBOUNCE_TIME);
      return LEFT;
    }
    if (digitalRead(RIGHT_BUTTON_PIN) == HIGH) {
      while (digitalRead(RIGHT_BUTTON_PIN) == HIGH) { }
      delay(DEBOUNCE_TIME);
      return RIGHT;
    }
  }
  return NO_PRESS;
}

bool player_repeats_sequence(int sequence[], int length) {
  Serial.print("You pressed: ");
  while (digitalRead(LEFT_BUTTON_PIN) == HIGH || digitalRead(RIGHT_BUTTON_PIN) == HIGH) { }

  for (int i = 0; i < length; i++) {
    int button = get_button();
    if (button == NO_PRESS) {
      Serial.println();
      Serial.print("Too slow! ");
      return false;
    }
    Serial.print(letter_of(button));
    if (button != sequence[i]) {
      Serial.println();
      Serial.print("Wrong! ");
      return false;
    }
  }
  Serial.println();
  return true;
}

void play_game() {
  int sequence[MAX_LEVEL];
  int level = 1;
  bool still_playing = true;

  Serial.println("Game starting...");
  play_intro_tune();
  delay(500);

  while (still_playing && level <= MAX_LEVEL) {
    Serial.println();
    Serial.print("Level ");
    Serial.print(level);
    Serial.println(":");

    sequence[level - 1] = random(2);
    show_sequence(sequence, level);

    if (player_repeats_sequence(sequence, level)) {
      play_success_sound();
      if (level < MAX_LEVEL) {
        Serial.print("Correct! Move to Level ");
        Serial.print(level + 1);
        Serial.println("!");
      }
      level = level + 1;
      delay(500);
    } else {
      Serial.println("Game Over!");
      play_error_sound();
      play_game_over_tune();
      still_playing = false;
    }
  }

  if (still_playing) {
    Serial.println("You beat every level! You win!");
  }
}

void setup() {
  pinMode(LEFT_LED_PIN, OUTPUT);
  pinMode(RIGHT_LED_PIN, OUTPUT);
  pinMode(LEFT_BUTTON_PIN, INPUT);
  pinMode(RIGHT_BUTTON_PIN, INPUT);
  pinMode(SPEAKER_PIN, OUTPUT);
  Serial.begin(9600);
  randomSeed(analogRead(A0));
}

void loop() {
  play_game();
  Serial.println();
  Serial.println("New game in 3 seconds...");
  Serial.println();
  delay(3000);
}





