#pragma once

#include "Deck.h"

/**
 * @brief Manages the rules and flow of a Flux Deck game.
 */
class FluxGame
{
private:
	// The deck used during the game.
	Deck deck;

	/**
	 * @brief Stores the current round number.
	 */
	int currentRound;

	/**
	 * @brief Converts a card's letter into its numerical value.
	 * 
	 * @param value The card value from A to E.
	 * @return The corresponding numerical value from 1 to 5.
	 */
	int getCardValue(char value) const;


public:
	/**
	 * @brief Constructs a new Flux Deck game. 
	 */
	FluxGame();

	/**
	 * @brief Starts and manages the Flux Deck game.
	 */
	void play();
};