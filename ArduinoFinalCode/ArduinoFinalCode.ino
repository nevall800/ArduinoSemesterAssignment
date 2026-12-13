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

  bool inRange;

  int MIN, MAX;
  
  int gameState = 0; // 0 red, 1 yellow, 2 green

  unsigned long waitStart = 0; // the time that the random wait starts in gamestate 1

  unsigned long greenStart = 0; // time that green led turns on, starts reaction time counter

  unsigned long reactionTime = 0;

  long randWait;

  bool lastButtonState = HIGH; // initialize button as not pressed

  unsigned long  startTimerOutRange = 0; // start timer when hand is out of range to account for sensor inconsistancy

  bool roundComplete = false;

  bool lastReactionButtonState = HIGH; // read button in game loop

  bool ignoreNextRelease = false; // ignore the reaction button so the curent game mode stays the same

  unsigned long lastDistancePrint = 0; 


  

// -------------------------------
// SETUP, LOOP, RUNGAME
// -------------------------------


void setup() {
  // put your setup code here, to run once:
  // Individual LED setup
  pinMode(ledG, OUTPUT);
  pinMode(ledY, OUTPUT);
  pinMode(ledR, OUTPUT);
  // button setup
  pinMode(buttonPin, INPUT_PULLUP);
  // input and output of distance sensor setup
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  // single RGB setup
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  // speed the computer can talk to arduino
  Serial.begin(9600);
  // makes sure each random isnt repeated if arduino is reset
  randomSeed(analogRead(A0));
  //send initial mode
  sendMode();
}


void loop() {
  // put your main code here, to run repeatedly:
  // only if game mode not selected, be able to select a new game mode

  bool buttonState = digitalRead(buttonPin);

  //if button pressed record time
  if (buttonState == LOW && lastButtonState == HIGH) {
    pressStart = millis();
  }

  //if button is pressed and not already been held down to select
  if (buttonState == LOW && !alreadyHeld) {
    
    // if amount of time pressed more then 1 second
    if (millis() - pressStart >= 1000) {
      alreadyHeld = true; // cannot loop continuously

      if (!selected) {
        selected = true;
        gameMode = counter;
      }

      else {
        digitalWrite(ledR, LOW);
        digitalWrite(ledG, LOW);
        digitalWrite(ledY, LOW);
        selected = false;
        gameMode = 4;
        gameState = 0;
        startTimerOutRange = 0;
      }
    }
  }

  
  // if button RELEASED, not held
  if (buttonState == HIGH && lastButtonState == LOW) {
    alreadyHeld = false;

    if (ignoreNextRelease) {
      ignoreNextRelease = false;
    }

    else if (!selected && millis() - pressStart < 1000) {
      counter++;

      if (counter > 2) {
        counter = 0;
      }

      sendMode();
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
    //sendRestOfData();
    runPracticeMode();
  }

  else if (gameMode == 1) {
    runNormalMode();
  }

  else if (gameMode == 2) {
    runHardMode();
  }
}

void runGame() {
  float distance = -1;

  if (gameState == 0 || gameState == 1) {
    distance = getDistance();
    insideRange(distance);

    // print distance every 200 ms
    if (distance != -1 && millis() - lastDistancePrint >= 200){
      Serial.print("{\"type\":\"distance\",\"distance_cm\":");
      Serial.print(distance);
      Serial.println("}");

      lastDistancePrint = millis();
    }
  }
  

  if (gameState == 0) {
    digitalWrite(ledR, HIGH);
    if (inRange) {
      gameState = 1;
      randWait = random(1000, 4001); // cant be created above, or it will use the same random values instead of generating new ones

      waitStart = millis();

      digitalWrite(ledR, LOW);
      digitalWrite(ledG, LOW);
      digitalWrite(ledY, HIGH);
    }
  }

  else if (gameState == 1) {
    if (!inRange) {
      // start timer when out of range to account for glitches/sensor inconsistancy
      if (startTimerOutRange == 0) {
        startTimerOutRange = millis();
      }

      if (millis() - startTimerOutRange >= 500) {
        gameState = 0;
        startTimerOutRange = 0; //RESET TIMER OR EVIL LOOP
        digitalWrite(ledG, LOW);
        digitalWrite(ledY, LOW);
        digitalWrite(ledR, HIGH);
      }
    }
    else {
      // RESET TIMER OTHERWISE WORKS FIRST TIME NOT AFTER
      startTimerOutRange = 0;

      if (millis() - waitStart >= randWait) {
        // START REACTION TIMING
        gameState = 2;
        greenStart = millis();

        lastReactionButtonState = HIGH;

        digitalWrite(ledR, LOW);
        digitalWrite(ledY, LOW);
        digitalWrite(ledG, HIGH);
      }
    }
  }
  
  else if (gameState == 2) {
    
    bool buttonState = digitalRead(buttonPin);

    if (buttonState == LOW && lastReactionButtonState == HIGH) {
      reactionTime = millis() - greenStart;

      roundComplete = true;
      ignoreNextRelease = true; // stops the game mode from changing when a round is done
      //RESET SO NO EVIL LOOP
      selected = false;
      alreadyHeld = true;
      gameMode = 4;
      gameState = 0;
      startTimerOutRange = 0;

      digitalWrite(ledG, LOW);
      
    }
    lastReactionButtonState = buttonState;
  }
  
}

// -------------------------------
// RETRIEVE DATA
// GETMODENAME, SETCOLOR, GETDISTANCE, INSIDERANGE
// -------------------------------


const char* getModeName() {
  if (counter == 0) {
    return "Practice (Teal)";
  }
  if (counter == 1) {
    return "Normal (Purple)";
  }
  if (counter == 2) {
    return "Hard (Pink)";
  }

  return "Unknown";
}

void setColor(int red, int green, int blue) {
  analogWrite(redPin, red);
  analogWrite(greenPin, green);
  analogWrite(bluePin, blue);
}

float getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(10);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  unsigned long timePassed = pulseIn(echoPin, HIGH, 30000);

  if (timePassed == 0) {
    return -1;
  }

  // sound travels 343 m/s, but i need microseconds and cm, so converted is 0.0343 and /2 because sound travels there and back
  float distance = timePassed * 0.0343 / 2;

  return distance;
}

void insideRange(float distance) {
  if (distance > MIN && distance < MAX) {
    inRange = true;
  }
  else {
    inRange = false;
  }
}

// -------------------------------
// PRINT DATA FOR NODE RED
// ALL IN JSON FORMAT
// -------------------------------

void sendReaction(String mode) {
  Serial.print("{\"type\":\"reaction\",");
  Serial.print("\"mode\":\"");
  Serial.print(mode);
  Serial.print("\",");
  Serial.print("\"reaction_ms\":");
  Serial.print(reactionTime);
  Serial.println("}");
}

void sendMode() {
  Serial.print("{\"type\":\"mode\",");
  Serial.print("\"mode\":\"");
  Serial.print(getModeName());
  Serial.println("\"}");
}
  
// -------------------------------
// GAME MODE FUNCTIONS
// PRACTICE, NORMAL, HARD
// -------------------------------

// 0 = practice mode
void runPracticeMode() {
  MIN = 30;
  MAX = 50;
  runGame();

  if (roundComplete) {
    sendReaction("Practice");
    roundComplete = false;
  }
}

// 1 = Normal mode
void runNormalMode() {
  MIN = 30;
  MAX = 50;
  runGame();

  if (roundComplete) {
    sendReaction("Normal");
    roundComplete = false;
  }

}

// 2 = Hard mode
void runHardMode() {
  MIN = 100;
  MAX = 150;
  runGame();

  if (roundComplete) {
    sendReaction("Hard");
    roundComplete = false;
  }
}
