#pragma once

#include "Deck.h"

/**
 * @brief Manages the rules and flow of a Flux Deck game.
 */
class Game
{
private:
	// The deck used during the game.
	Deck deck;

	/**
	 * @brief Stores the current round number.
	 */
	int currentRound;

	/**
	 * @brief Stores the total number of rounds in a game.
	 */
	int totalRounds;

	/**
	 * @brief Stores the computer's total score. 
	 */
	int computerScore;

	/**
	 * @brief Stores the human player's total scores.
	 */
	int humanScore;

	/**
	 * @brief Converts a card's letter into its numerical value.
	 * 
	 * @param value The card value from A to E.
	 * @return The corresponding numerical value from 1 to 5.
	 */
	int getCardValue(char value) const;

	/**
	 * @brief Displays the current scores of both players.
	 */
	void displayScores() const;

	/**
	 * @brief Displays a player's card.
	 *
	 * @param card Pointer to the card to display.
	 * @param playerName Name of the player who owns the card.
	 */
	void displayCard(const Card* card, const std::string& playerName) const;

	/**
	 * @brief Plays a single round of Flux Deck.
	 *
	 * @details Applies the game stages and updates the players' scores.
	 *
	 * @return True if the round completes successfully, false if an error occurs.
	 */
	bool playRound();

public:
	/**
	 * @brief Constructs a new Flux Deck game. 
	 */
	Game();

	/**
	 * @brief Starts and manages the Flux Deck game.
	 */
	void play();

	/**
	 * @brief Adjusts a card's value according to the round number.
	 *
	 * @param value The original numerical value of the card.
	 * @param round The current round number.
	 * @return The adjusted card value.
	 */
	static int adjustCardValue(int value, int round);

	/**
	 * @brief Calculates the bonus based on two planetary suits.
	 *
	 * @param playerSuit The suit of the player's card.
	 * @param opponentSuit The suit of the opponent's card.
	 * @return The suit bonus (0, 1 or 2).
	 */
	static int getSuitBonus(const std::string& playerSuit, const std::string& opponentSuit);

	/**
	 * @brief Determines the winning charge for a round.
	 *
	 * @param round The current round number.
	 * @return True for a positive charge, false for a negative charge.
	 */
	static bool getWinningCharge(int round);

	/**
	 * @brief Determines the result when two cards have equal values.
	 *
	 * @param computerCharge The computer card's charge.
	 * @param humanCharge The human card's charge.
	 * @param round The current round number.
	 * @return 1 if the computer wins, 2 if the human wins, or 0 for a draw.
	 */
	static int compareCharges(bool computerCharge, bool humanCharge, int round);

};