  // define all physial elements with pin numbers and names
  const int ledG = 2;
  const int ledY = 3;
  const int ledR = 4;

  const int buttonPin = 5;

  const int trigPin = 12;
  const int echoPin = 13;

  const int redPin = 9;
  const int greenPin = 10;
  const int bluePin = 11;

  int counter = 0;

  unsigned long pressStart = 0;
  bool selected = false;

  bool alreadyHeld = false; // stops it from looping a bajillion times through 

  int gameMode = 4; // no game mode selected yet


void setup() {
  // put your setup code here, to run once:
  // Individual LED setup
  pinMode(ledG, OUTPUT);
  pinMode(ledY, OUTPUT);
  pinMode(ledR, OUTPUT);
  // Button setup
  pinMode(buttonPin, INPUT_PULLUP);
  // Input and output of distance sensor setup
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  // Single RGB setup, multiple variables because each pin has a different value, like a color picker slider
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  // speed the computer can talk to arduino
  Serial.begin(9600);
}

// set color of RGB
void setColor(int red, int green, int blue) {
  // use this to select the RGB three colors for game modes
  analogWrite(redPin, red);
  analogWrite(greenPin, green);
  analogWrite(bluePin, blue);
}

// return the distance detectewd by the sensor
float getDistance() {
  // Send the short sound for it to be picked up by the echo
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  int timePassed = pulseIn(echoPin, HIGH, 30000);

  // sound travels 343 m/s, but i need microseconds and cm, so converted is 0.0343 and /2 because sound travels there and back
  float distance = timePassed * 0.0343 / 2;

  return distance;
}

void loop() {
  // put your main code here, to run repeatedly:
  

  bool buttonState = digitalRead(buttonPin);
  // static makes sure the variable keeps its value between loop cycles
  static bool lastButtonState = digitalRead(buttonPin);


  //if button on and off quickly switch color using counter
  if (buttonState == LOW && lastButtonState == HIGH) {
    pressStart = millis();
    Serial.println("button");
  }

  //if button is pressed and not already been held down to select
  if (buttonState == LOW && !alreadyHeld) {
    // if amount of time pressed more then 1 second
    if (millis() - pressStart >= 1000) {
      alreadyHeld = true; // cannot loop continuously

      if (!selected) {
        selected = true;
        Serial.println("Color selected");
        gameMode = counter;
        Serial.print(gameMode);
        Serial.println(" game mode");
      }
      else {
        selected = false;
        gameMode = 4; // set game mode to lack of selection
        Serial.println("Color DE-selected");
        Serial.print(gameMode);
        Serial.println(" game mode -> no game mode selected");
      }
    }
  }

  
  // if button RELEASED
  if (buttonState == HIGH && lastButtonState == LOW) {
    // nothing selected and millisecods minus start time less than 1 second, cout up for led color
    alreadyHeld = false;
    if (!selected && millis() - pressStart < 1000) {
      counter++;
      if (counter > 2) {
        counter = 0;
      }
    }
  }

  // after each loop set the state of the button to the last button state
  lastButtonState = buttonState;


  if (counter == 0) {
    setColor(0, 128, 200); // Teal PRACTICE
  }

  else if (counter == 1) {
    setColor(130, 0, 200); // Purple NORMAL
  }

  else if (counter == 2) {
    setColor(255, 10, 10); // Pink HARD
  }


  // RUN SELECTED GAME MODE
  if (gameMode == 0) {
    runPracticeMode();
  }

  else if (gameMode == 1) {
    runNormalMode();
  }

  else if (gameMode == 2) {
    runHardMode();
  }
}

// -------------------------------
// GAME MODE FUNCTIONS
// PRACTICE, NORMAL, HARD
// -------------------------------

// RED LIGHT - game ready, player not in correct distance
// YELLOW LIGHT - game ready, player ready at correct distance
// random amount of time between 1000-4000 ms
  // so that it doesnt block 1 2 3 or 4 seconds and it can be anything in between
// GREEN LIGHT - GO!

// 0 = practice mode
void runPracticeMode() {
  // this mode is the same as Normal, but the only information that will display on the dashboard is the reaction time.
  //Serial.println("RUNNING PRACTICE MODE");
  float distance = getDistance();
  Serial.println(distance);
  delay(200);
  // gameMode = 4;
}

// 1 = Normal mode
void runNormalMode() {
  // this mode will require the player's hands to be 30-50 cm from the distance sensor
  Serial.println("RUNNING NORMAL MODE");
  // gameMode = 4;
}

// 3 = Hard mode
void runHardMode() {
  // this mode will also almost be the same as Normal, but the player must be 100-150 cm from the distance sensor
  Serial.println("RUNNING HARD MODE");
  // gameMode = 4;
}
