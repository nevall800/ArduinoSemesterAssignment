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

  bool lastRange;
  
  int gameState = 0; // 0 red, 1 yellow, 2 green
  unsigned long waitStart = 0;
  unsigned long greenStart = 0;

  unsigned long reactionTime = 0;

  long randWait;

  bool lastButtonState = HIGH;
  unsigned long startOutRange = 0;

  long sendMillis = 0;

  bool roundComplete = false;

  bool lastReactionButtonState = HIGH;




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

  //send initial mode
  sendMode();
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
  digitalWrite(trigPin, LOW);
  delayMicroseconds(10);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  int timePassed = pulseIn(echoPin, HIGH, 30000);

  // sound travels 343 m/s, but i need microseconds and cm, so converted is 0.0343 and /2 because sound travels there and back
  float distance = timePassed * 0.0343 / 2;

  return distance;
}

void runGame() {
  float distance = getDistance();
    insideRange(distance);

  if (gameState == 0) {
    digitalWrite(ledR, HIGH);
    //Serial.println("normal mode, game state 0");
    if (inRange) {
      gameState = 1;
      randWait = random(1000, 4001); // cant be created above, or it will use the same random values instead of generating new ones

      waitStart = millis();

      //Serial.println("normal mode, game state 1");

      digitalWrite(ledR, LOW);
      digitalWrite(ledG, LOW);
      digitalWrite(ledY, HIGH);
    }
  }

  else if (gameState == 1) {
    if (!inRange) {
      // start timer when out of range to account for glitches/sensor inconsistancy
      // hands must be out of range for one full second
      if (startOutRange == 0) {
        startOutRange = millis();
      }

      if (millis() - startOutRange >= 1000) {
        gameState = 0;
        startOutRange = 0; //RESET TIMER OR EVIL LOOP
        //Serial.println("back to normal mode game state 0 because of out of range for 1 sec");
        digitalWrite(ledG, LOW);
        digitalWrite(ledY, LOW);
        digitalWrite(ledR, HIGH);
      }
    }
    else {
      // RESET TIMER OTHERWISE WORKS FIRST TIME NOT AFTER
      startOutRange = 0;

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
    // detect button press same as lights earlier
    if (buttonState == LOW && lastReactionButtonState == HIGH) {
      reactionTime = millis() - greenStart;

      roundComplete = true;

      //RESET SO NO EVIL LOOP
      selected = false;
      alreadyHeld = false;
      gameMode = 4;
      gameState = 0;
      digitalWrite(ledG, LOW);
    }
    lastReactionButtonState = buttonState;
  }
  
}

void insideRange(float distance) {
  
  if (distance > MIN && distance < MAX) {
    inRange = true;
    if (lastRange != inRange) {
      //Serial.println(inRange);
    }
    
  }
  else {
    inRange = false;
    if (lastRange != inRange) {
      //Serial.println(inRange);
    }
  }
  lastRange = inRange;
}

//return mode name so i can print to dashboard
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
}


void loop() {
  // put your main code here, to run repeatedly:
  // only if game mode not selected, be able to select a new game mode

  bool buttonState = digitalRead(buttonPin);
  if (gameMode == 4) {
    //if button on and off quickly switch color using counter
    if (buttonState == LOW && lastButtonState == HIGH) {
      pressStart = millis();
      //Serial.println("button");
    }

    //if button is pressed and not already been held down to select
    if (buttonState == LOW && !alreadyHeld) {
      // if amount of time pressed more then 1 second
      if (millis() - pressStart >= 1000) {
        alreadyHeld = true; // cannot loop continuously

        if (!selected) {
          selected = true;
          //Serial.println("Color selected");
          gameMode = counter;
          //Serial.print(gameMode);
          //Serial.println(" game mode");
        }
        else {
          digitalWrite(ledR, LOW);
          digitalWrite(ledG, LOW);
          digitalWrite(ledY, LOW);
          selected = false;
          gameMode = 4; // set game mode to lack of selection
          gameState = 0;
          startOutRange = 0;
          //Serial.println("Color DE-selected");
          //Serial.print(gameMode);
          //Serial.println(" game mode -> no game mode selected");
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
        sendMode();
      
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
    //sendRestOfData();
    runPracticeMode();
  }

  else if (gameMode == 1) {
    runNormalMode();
  }

  else if (gameMode == 2) {
    runHardMode();
  }
  // -----------------------------------------------------------------------------------------------------------------------------------------------------------------------
  static unsigned long lastTest = 0;

if (millis() - lastTest >= 1000) {
  lastTest = millis();

  Serial.println("{\"type\":\"test\",\"message\":\"hello\"}");
}
}

// -------------------------------
// GAME MODE FUNCTIONS
// PRACTICE, NORMAL, HARD
// -------------------------------

// RED LIGHT - game ready, player not in correct distance
// YELLOW LIGHT - game ready, player ready at correct distance
// random amount of time between 1000-4000 ms
// GREEN LIGHT - GO!

// --------------------------
// NODE RED HERE send from in the modes
// all data sent to Node-RED needs to be in JSON format so that the different values can be routed to different things on my dashboard
// ALSO the constantly updating data cant be sent with the reaction time data because the reaction time is once per round, not every # ms
// new line (ln) tells node red that the message ended, each message is seperate prints squished together until they get a new line
//  --> because C++ doesnt have the ($"{}") thing like C# does ot add varibles to print lines
// --------------------------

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
  /*Serial.print("{\"type\":\"mode\",");
  Serial.print("\"mode\":\"");
  Serial.print(getModeName());
  Serial.println("\"}");
  */
  Serial.print("{");
  Serial.print("\"type\":\"mode\",");
  Serial.print("\"mode\":\"");
  Serial.print(getModeName());
  Serial.print("\",");
  Serial.print("\"time\":");
  Serial.print(millis());
  Serial.println("}");
}

// 0 = practice mode
void runPracticeMode() {
  // this mode is the same as Normal, but the only information that will display on the dashboard is the reaction time.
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
  // this mode will require the player's hands to be 30-50 cm from the distance sensor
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
  // this mode will also almost be the same as Normal, but the player must be 100-150 cm from the distance sensor
  MIN = 100;
  MAX = 150;
  runGame();

  if (roundComplete) {
    sendReaction("Hard");
    roundComplete = false;
  }
}
