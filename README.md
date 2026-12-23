# Flux Deck - C++ Card Game

![C++](https://img.shields.io/badge/Language-C++-blue)
![Console](https://img.shields.io/badge/Interface-Console-lightgrey)
![OOP](https://img.shields.io/badge/Programming-OOP-green)
![Pointers](https://img.shields.io/badge/Memory-Pointers-orange)

A **C++ console-based card game** featuring planetary suits, letter values, and positive or negative charges.

## Overview

This project demonstrates Object-Oriented Programming (OOP), pointers, dynamic memory management and C++ data structures.

Flux Deck is played between a computer and a human player using a deck of 50 unique cards.

The application includes:
- A complete deck of 50 cards
- Five-card hands for both players
- Automatic card selection and replacement
- Five rounds with three stages of card comparison
- Score tracking and a final winner

The game is designed to be simple, structured and easy to follow.

## Key Features

- **Card Management:** Each card has a letter, planetary suit and charge.
- **Deck Management:** Creates and shuffles 50 unique cards.
- **Five-Card Hands:** Automatically deals and replaces cards.
- **Game Rules:** Applies letter adjustments, planetary bonuses and charge comparisons.
- **Score Tracking:** Displays scores after each round.
- **Automated Testing:** Verifies card properties, game rules and deck behaviour.

## Technology Stack

- **Language:** C++
- **Development Environment:** Visual Studio 2022
- **Programming Style:** Object-Oriented Programming (OOP)
- **Data Structures:** `std::vector` and arrays
- **Memory Management:** Pointers, `new` and `delete`
- **Version Control:** Git and GitHub

## Project Structure

    Flux-Cards/
    ├── Card.h
    ├── Card.cpp
    ├── Deck.h
    ├── Deck.cpp
    ├── Game.h
    ├── Game.cpp
    ├── main.cpp
    ├── Flux-Cards-Tests/
    ├── Flux-Cards.slnx
    └── README.md

## Installation

### Prerequisites

- Visual Studio 2022
- Desktop development with C++ workload
- Git (optional)

### Steps

1. Clone the repository:

   git clone https://github.com/alessioriga/Flux-Cards.git

2. Open the project:

   - Launch Visual Studio 2022.
   - Open `Flux-Cards.slnx`.

3. Run the application:

   - Set `Flux-Cards` as the startup project.
   - Press `Ctrl + F5`.

## How to Use

1. Start the application.
2. The deck is shuffled and five cards are dealt to each player.
3. Both players automatically play one card per round.
4. The game applies the three stages of comparison.
5. Played cards are replaced with new cards from the deck.
6. The scoreboard is updated after each round.
7. After five rounds, the final winner is announced.

## Game Rules

### Stage 1 - Letter Adjustment

- Odd rounds decrease each card's value by one.
- Even rounds increase each card's value by one.
- Cards that fall outside the A–E range automatically lose.
- If both cards fall outside the range, neither player scores.

### Stage 2 - Planetary Suit Bonus

Planetary suits are compared using a circular relationship.

- A narrow win adds one to the card value.
- A decisive win adds two to the card value.
- Matching suits receive no bonus.

### Stage 3 - Card Comparison

- The card with the higher adjusted value wins.
- If values are equal, charges determine the winner.
- Negative charges win in odd rounds.
- Positive charges win in even rounds.
- If charges are also equal, both players receive one point.

## Testing

The project includes a separate `Flux-Cards-Tests` application using C++ assertions.

The tests cover:
- Card properties
- Letter adjustments
- Planetary suit bonuses
- Charge comparisons
- Initial scores
- Deck size and card uniqueness
- Valid and invalid card indices
- Deck shuffling and card preservation

To run the tests, set `Flux-Cards-Tests` as the startup project and press `Ctrl + F5`.

## Future Improvements

- Allow the human player to select cards manually.
- Introduce a basic computer strategy.
- Add a discard pile and deck recycling for longer games.
