# Arduino Semester Assignment



**Concept: what your object does and for whom (max. 150 words).**

My project is a game to test your reaction time. It is made for anyone who is looking to test their movement and reaction time or simply play a fun and engaging game.



When you start the game, you will have to choose one of the three game modes by pressing a button and choosing the color that aligns with the mode you want.

Practice Mode (Teal): You will be able to play the game just like the Normal Mode, but the times will display on the screen after each round, but will not be recorded on a graph.
Normal Mode (Purple): The game continues as usual, recording the times after each round and adding to a graph to show the rate of change.
Hard Mode (Pink): The game continues as the Normal mode would, but you need to be between 100 and 150 cm away for the game to start.

Once you have chosen a game mode, a red LED will turn on; you will need to pull your hands back from the game board and distance sensor. Once the game has registered you far enough away, it will turn on a yellow LED, then a random amount of time will pass (1-3 seconds), and after this happens, the green LED will turn on, and you will need to press the button as quickly as possible, and a time will be recorded. If you press the button or get too close to the button before the lights turn off, it will register as too close and reset the random timer, and prevent you from starting the game.



**Your tier.**  
1



**Which live statistics you calculate and why they are useful for your user.**  
The amount of time between the lights turning off and the button being pressed will be recorded. The practice mode lets you get a feel for the game without affecting your scores; then the Normal mode and Hard mode will record your scores and input them in a graph on the dashboard so that you can see how much you improve.

I will also have a gauge with live data of how far you are from the Arduino so that it is easier to see how much you need to move.
**How to run it (libraries, COM port, Node-RED nodes).**

COM port 3



**Process \& reflection (max. 1 page): your plan vs. what actually happened, the biggest problem and how you solved it, what you would do differently, and which sources or tools you used.**







Sources or Tools:

youtube.com/watch?v=ZqQgxgnH9wg\&t=161s

youtube.com/watch?v=96UNSmE5L5o\&t=392s

youtube.com/watch?v=06GN5Af3SCU\&t=161s

youtube.com/watch?v=cIfC-pWSbRw\&t=13s

youtube.com/watch?v=CY1slsJDMXY\&t=27s

youtube.com/watch?v=Ol6x5mjeu4w

youtube.com/watch?v=qn8SP93L3iQ

youtube.com/watch?v=ryEFNy1E\_LU

arduino.stackexchange.com

docs.arduino.cc

Claude

stackoverflow.com/questions

nodered.org/docs/faq/interacting-with-Arduino

flowfuse.com/blog/2025/02/interacting-with-arduino-using-node-red/

