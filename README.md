# Arduino Semester Assignment



**Concept: what your object does and for whom (max. 150 words).**



**LINK TO VIDEO DEMO: youtu.be/BFcws8\_tyhw**



My project is a game to test your reaction time. It is made for anyone who is looking to test their movement and reaction time or simply play a fun and engaging game.



When you start the game, you will have to choose one of the three game modes by pressing a button and choosing the color that aligns with the mode you want.

Practice Mode (Teal): You will be able to play the game just like the Normal Mode, but the times will display on the screen after each round and will not be recorded on a graph.
Normal Mode (Purple): Times are recorded and plotted round by round on a graph to show the rate of change.
Hard Mode (Pink): The game continues as the Normal mode would, but you need to be between 100 and 150 cm away for the game to start.

Once you have chosen a game mode, a red LED will turn on; you will need to pull your hands back from the game board and distance sensor. Once the game has registered you far enough away, it will turn on a yellow LED, then a random amount of time will pass (1-4 seconds), and after this happens, the green LED will turn on, and you will need to press the button as quickly as possible, and a time will be recorded. If you get too close to the button before the green light turns on, it will register as too close and reset the random timer, and prevent you from starting the game.



**Your tier.**  
1



**Which live statistics you calculate and why they are useful for your user.**

Current Game Mode: Displays current game mode, based on RGB LED. Allows the user to clearly know which game mode is showing, without having to immediately know which color corresponds to which game mode.

Practice Mode Result: Most recent reaction time from practice mode. No scores are recorded, only the last practice round so players can get a feel for the game.

Normal Mode Graph: All scores from Normal Mode, plotted on a line chart. Allows players to see if they improved, and by how much.

Best Normal Mode Reaction Time: the lowest score recorded from Normal Mode. Allows players to see their best round or test against their friends' best rounds.

Hard Mode Graph: All scores from Hard Mode, plotted on a line chart. Allows players to see if they improved, and by how much.

Best Hard Mode Reaction Time: The lowest score recorded from Hard Mode. Allows players to see their best round or test against their friends' best rounds.

Current Distance: Live data (during game states 0 and 1) of how far you are from the Arduino so that it is easier to see if you need to be closer or further.

Reset Data Button: Resets all graphs and Practice mode results so the player can start fresh or compare friends' scores.

Reset Best Times: Resets the Best Times, and not the rest of the data, so the player can reset the best score without resetting the graphs.

Notifications: When a new Best Reaction time is recorded, a notification matching the color of the mode is shown with the new time.



**How to run it (libraries, COM port, Node-RED nodes).**

COM port 3

Node-RED Nodes: COM3, JSON, switch, change, function, text, chart, notification, gauge, button, template, debug

Ran by uploading code in Arduino IDE, then disconnecting and connecting Node-RED (v24.24.0), deploying and playing!

Node-RED Palette: node-red, node-red-dashboard, node-red-node-serialport





**Process \& reflection (max. 1 page): your plan vs. what actually happened, the biggest problem and how you solved it, what you would do differently, and which sources or tools you used.**



My plan for this project was a simple reaction game. I originally planned on going for a tier 2 project, but quickly realized that I did not feel like I could effectively make what tier 2 required, so I downgraded to tier 1.

I struggled to understand how the wiring worked for a long time, and watched many videos on that. Even after my project was fully wired, I still felt like I didn't understand why it worked; I just knew it did, so I went to Hanne's house and got help from her dad, which really helped me understand how button states and wiring worked.

The biggest problem I had in my code itself was consistently printing the distance values. It was not too hard printing the values themselves, but I really wanted them to be printed the whole time the Arduino was running, not just when the game was running. Unfortunately, I realized that even using millis() this was not possible, so I ended up having live distance only display while in game state 0 or 1 (red LED and yellow LED).

The biggest technical issue I had, Celia and Hanne had as well. My Node-RED would not consistently receive Arduino's data. I spent at least 3 hours one day trying to figure out why the data was not live, and instead came in bursts of information every 5-10 seconds. Eventually, Hanne figured out that it was the version of Node-RED we were using, and we had to downgrade to v24.24.0 to get accurately timed information.

If I were to do this project again, I think I would go for a less game-like project and something more data-driven. I think it would have been really interesting to make some sort of light sensor or humidity sensor, then I could have spent more time on my dashboard and with the data, instead of so much time making sure my game ran correctly.

Even though I simplified my project, I am happy with the result, and I think I made a nice little game.



**Sources or Tools:**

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

Claude/ChatGPT

stackoverflow.com/questions

nodered.org/docs/faq/interacting-with-Arduino

flowfuse.com/blog/2025/02/interacting-with-arduino-using-node-red/

