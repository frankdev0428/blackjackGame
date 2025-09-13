# Blackjack Game (v--1 Backend)

This is a simple version of the classic Blackjack card game, built in C++.  
It runs entirely in the terminal and focuses on the backend logic of Blackjack without a graphical interface.  

## Features
- Player vs Dealer setup
- Card dealing and hand value calculation
- Hit or Stand decision making
- Dealer reveals hand after player stands
- Loop to play multiple rounds

## How to Run
1. Clone the repository:
   ```bash
   git clone https://github.com/frankdev0428/blackjackGame.git
Navigate to the project folder:

bash
Copy code
cd blackjackGame
Compile the program:

bash
Copy code
g++ app.cpp -o blackjack
Run the executable:

bash
Copy code
./blackjack
Sample Gameplay
Here’s what it looks like in the terminal:


Example round:

vbnet
Copy code
Dealer's hand: 7 of Hearts [Hidden]
Player's hand: J of Clubs A of Hearts
Your hand value: 21
Do you want to hit or stand? (h/s): h
Your hand value: 14
Do you want to hit or stand? (h/s): h
Your hand value: 18
Do you want to hit or stand? (h/s): s
Dealer's hand value: 17
Dealer's hand: 7 of Hearts 10 of Clubs
Player's hand: J of Clubs A of Hearts 3 of Clubs 4 of Diamonds
Player wins!
Current Version
v--1: Initial backend setup with basic Blackjack framework.

Future Improvements
Add betting system with chips

Multiple players support

Special rules: split, double down, blackjack payout

Cleaner and more formatted terminal output
