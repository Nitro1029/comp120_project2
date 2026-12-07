# Simon Says - Arduino Memory Game
### COMP 120 - Project 2 by Adrian Lis and Eric Lis 


## Overview

This project is an Arduino-based Simon Says memory game that uses two LEDs, two pushbuttons, and a piezo speaker. The game begins by generating a random sequence of flashing LEDs. The player must memorize the sequence and repeat it by pressing the corresponding pushbuttons in the correct order. Each time the player successfully completes a sequence, the game increases in difficulty by adding another step to the sequence. If the player presses the wrong button or runs out of time, the game ends and provides audio feedback. The goal is to successfully complete all 20 levels without making a mistake.

## Hardware and Components

The following components are required to build the Simon Says game:

- 1 Arduino Uno
- 1 breadboard
- 2 LEDs (red and green)
- 2 pushbuttons
- 1 piezo speaker
- 2 x 330 ohm resistors
- 2 x 10k ohm resistors
- Jumper wires
- USB cable

## Pin Connections

The LEDs, pushbuttons, and piezo speaker are connected to the Arduino Uno through digital pins. Each component has a specific function during the game.

| Component | Arduino Pin | Pin Type | Description |
|---|---|---|---|
| Left LED | 12 | Output | Lights up when the left signal is generated. |
| Right LED | 11 | Output | Lights up when the right signal is generated. |
| Left Pushbutton | 7 | Input | Detects when the player selects the left LED. |
| Right Pushbutton | 6 | Input | Detects when the player selects the right LED. |
| Piezo Speaker | 8 | Output | Produces sound effects and provides audio feedback during the game. |

All components share a common ground (GND) connection with the Arduino Uno.

## Circuit Diagram and Wiring

All electronic components are assembled on a breadboard and connected to the Arduino Uno using jumper wires. Resistors are used to limit the current flowing through the LEDs and prevent damage. The circuit shares a common ground connection, and power is supplied through the Arduino's USB connection.

The image below shows the completed circuit and physical arrangement of the components.

<img width="4032" height="3024" alt="COMP 120 Physical arduino board" src="https://github.com/user-attachments/assets/1bb29a59-37c1-41ed-b8e8-824cb1410449" />


## Game Instructions

1. Connect the Arduino Uno to a power source using a USB cable.
2. Wait for the introductory melody and the game to display a sequence of flashing LEDs.
3. Carefully observe and memorize the order in which the LEDs flash.
4. Repeat the sequence by pressing the corresponding pushbuttons in the correct order.
5. The player has three seconds to make each selection.
6. If the sequence is entered correctly, the game plays a success sound, advances to the next level, and adds another step to the sequence.
7. If an incorrect button is pressed or the player runs out of time, the game plays an error sound and a game-over melody.
8. Successfully completing all 20 levels results in a victory.
9. A new game automatically begins after three seconds.

The objective is to reach the highest level possible without making a mistake.

## Code Explanation

The program is divided into multiple functions that control the LED sequences, detect player input, generate sounds, and manage the progression of the game.

### Main Functions

| Function | Description |
|---|---|
| `setup()` | Configures the Arduino pins, initializes serial communication at 9600 baud, and initializes the random number generator. |
| `loop()` | Runs the game continuously and starts a new game after three seconds. |
| `play_game()` | Controls the game, generates random sequences, manages levels, and determines whether the player wins or loses. |
| `show_light()` | Turns on the selected LED for 250 milliseconds and turns it off for 250 milliseconds. |
| `show_sequence()` | Displays the LED sequence and prints its order to the Serial Monitor. |
| `get_button()` | Detects which pushbutton is pressed and allows the player three seconds to respond. |
| `player_repeats_sequence()` | Compares the player's selections with the generated sequence to determine whether they are correct. |
| `letter_of()` | Converts the left and right signals into the characters L and R for the Serial Monitor. |
| `play_note()` | Produces a sound through the piezo speaker using a specified frequency and duration. |

### Sound Functions

| Function | Description |
|---|---|
| `play_intro_tune()` | Plays a melody when a new game begins. |
| `play_success_sound()` | Plays a sound after the player successfully completes a level. |
| `play_error_sound()` | Produces a low-frequency sound when the player makes a mistake or runs out of time. |
| `play_game_over_tune()` | Plays a descending melody when the player loses the game. |

### Game Settings

| Constant | Description | Value |
|---|---|---|
| `MAX_LEVEL` | Maximum number of levels | 20 |
| `LIGHT_TIME` | LED illumination time | 250 ms |
| `TIMEOUT` | Response time per button | 3000 ms |
| `DEBOUNCE_TIME` | Delay to prevent unwanted button readings | 50 ms |

The program also uses the Serial Monitor to display the current level, generated LED sequence, player selections, and game results.

## Setup and Installation

1. Download and install the Arduino IDE.
2. Download the Arduino source code from this GitHub repository.
3. Assemble the circuit according to the pin connections provided above.
4. Connect the Arduino Uno to the computer using a USB cable.
5. Open the Arduino source code in the Arduino IDE.
6. Navigate to **Tools > Board** and select Arduino Uno.
7. Navigate to **Tools > Port** and select the connected Arduino.
8. Click **Verify** to check the code for compilation errors.
9. Click **Upload** to transfer the program to the Arduino.
10. Open the Serial Monitor and set the baud rate to 9600 to view the LED sequences, current level, player inputs, and game results.

The game starts automatically once the program is uploaded and restarts three seconds after each completed game.

## Tinkercad Simulation

The Simon Says game was recreated in Tinkercad to simulate the physical Arduino circuit.

[Click here to access the Tinkercad simulation](https://www.tinkercad.com/things/kzBucaLDIWA/editel?returnTo=%2Fdashboard%2Fdesigns%2Fall&sharecode=WiJYVbixsZFy-TMmZP_e9CavHB2W51unOFThgt2jrjI)

### Complete Circuit Diagram

The circuit diagram below shows the complete arrangement of the Arduino Uno, breadboard, LEDs, pushbuttons, resistors, piezo speaker, and connecting wires.

<img width="1359" height="662" alt="Screenshot 2026-12-06 224924" src="https://github.com/user-attachments/assets/2455e138-70f7-4d75-a161-3f69e52ba3bd" />

### Future Improvements

The Simon Says game could be improved in the future by:

- Improving wire management and designing a protective enclosure to make the circuit more organized and durable.
