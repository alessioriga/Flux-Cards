
#include <cassert>
#include <iostream>

#include "Deck.h"
#include "Card.h"
#include "Game.h"

using namespace std;

int main()
{
    // Create a deck for testing.
    Deck deck;

    // Create a card with known properties.
    Card testCard('C', "Mars", true);

    // Verify that the card getters return the expected values.
    assert(testCard.getValue() == 'C');
    assert(testCard.getSuit() == "Mars");
    assert(testCard.getCharge() == true);

    cout << "Card properties test passed!" << endl;

    // Create a card with a negative charge.
    Card negativeCard('E', "Saturn", false);

    // Verify the card properties.
    assert(negativeCard.getValue() == 'E');
    assert(negativeCard.getSuit() == "Saturn");
    assert(negativeCard.getCharge() == false);

    cout << "Negative charge card test passed!" << endl;

    // Verify Stage 1 adjustments for odd rounds.
    assert(Game::adjustCardValue(3, 1) == 2);
    assert(Game::adjustCardValue(1, 3) == 0);

    // Verify Stage 1 adjustments for even rounds.
    assert(Game::adjustCardValue(3, 2) == 4);
    assert(Game::adjustCardValue(5, 4) == 6);

    cout << "Stage 1 value adjustment tests passed!" << endl;

    // Verify a narrow win gives a bonus of one.
    assert(Game::getSuitBonus("Mercury", "Venus") == 1);

    // Verify a decisive win gives a bonus of two.
    assert(Game::getSuitBonus("Mercury", "Mars") == 2);

    // Verify that the same suit gives no bonus.
    assert(Game::getSuitBonus("Mercury", "Mercury") == 0);

    // Verify that the losing suit receives no bonus.
    assert(Game::getSuitBonus("Venus", "Mercury") == 0);

    cout << "Stage 2 suit bonus tests passed!" << endl;

    // Verify that negative charge wins in odd rounds.
    assert(Game::getWinningCharge(1) == false);
    assert(Game::getWinningCharge(3) == false);
    assert(Game::getWinningCharge(5) == false);

    // Verify that positive charge wins in even rounds.
    assert(Game::getWinningCharge(2) == true);
    assert(Game::getWinningCharge(4) == true);
    assert(Game::getWinningCharge(6) == true);

    cout << "Stage 3 winning charge tests passed!" << endl;

    // Verify that the computer wins with a negative charge in odd rounds.
    assert(Game::compareCharges(false, true, 1) == 1);

    // Verify that the human wins with a positive charge in even rounds.
    assert(Game::compareCharges(false, true, 2) == 2);

    // Verify that equal charges result in a draw.
    assert(Game::compareCharges(true, true, 1) == 0);
    assert(Game::compareCharges(false, false, 2) == 0);

    cout << "Stage 3 charge comparison tests passed!" << endl;

    // Create a new game to verify the initial scores.
    Game game;

    // Verify that both players start with zero points.
    assert(game.getComputerScore() == 0);
    assert(game.getHumanScore() == 0);

    cout << "Initial scores test passed!" << endl;

    // Verify that the human wins with a negative charge in odd rounds.
    assert(Game::compareCharges(true, false, 1) == 2);

    // Verify that the computer wins with a positive charge in even rounds.
    assert(Game::compareCharges(true, false, 2) == 1);

    // Verify the circular suit order.
    assert(Game::getSuitBonus("Saturn", "Mercury") == 1);
    assert(Game::getSuitBonus("Saturn", "Venus") == 2);

    // Verify that the reverse direction gives no bonus.
    assert(Game::getSuitBonus("Mercury", "Saturn") == 0);

    // Verify that the deck contains exactly 50 cards.
    assert(deck.getCardCount() == 50);

    cout << "Deck size test passed!" << endl;

    // Verify that the first and last cards can be retrieved.
    assert(deck.getCard(0) != nullptr);
    assert(deck.getCard(49) != nullptr);

    cout << "Valid card index tests passed!" << endl;

    // Verify that invalid card indices return nullptr.
    assert(deck.getCard(50) == nullptr);
    assert(deck.getCard(100) == nullptr);

    cout << "Invalid card index tests passed!" << endl;

    // Check that no two cards have identical properties.
    bool hasDuplicates = false;

    for (size_t i = 0; i < deck.getCardCount(); i++)
    {
        const Card* firstCard = deck.getCard(i);

        for (size_t j = i + 1; j < deck.getCardCount(); j++)
        {
            const Card* secondCard = deck.getCard(j);

            if (firstCard->getValue() == secondCard->getValue() &&
                firstCard->getSuit() == secondCard->getSuit() &&
                firstCard->getCharge() == secondCard->getCharge())
            {
                hasDuplicates = true;
            }
        }
    }

    assert(!hasDuplicates);

    cout << "Unique cards test passed!" << endl;

    // Store the original card positions.
    const Card* originalCards[50] = {};

    for (size_t i = 0; i < deck.getCardCount(); i++)
    {
        originalCards[i] = deck.getCard(i);
    }

    // Shuffle the deck.
    deck.shuffle();

    // Check whether at least one card has changed position.
    bool orderChanged = false;

    for (size_t i = 0; i < deck.getCardCount(); i++)
    {
        if (originalCards[i] != deck.getCard(i))
        {
            orderChanged = true;
            break;
        }
    }

    assert(orderChanged);

    cout << "Deck shuffle test passed!" << endl;

    // Verify that every original card remains in the deck.
    for (size_t i = 0; i < deck.getCardCount(); i++)
    {
        bool cardFound = false;

        for (size_t j = 0; j < deck.getCardCount(); j++)
        {
            if (originalCards[i] == deck.getCard(j))
            {
                cardFound = true;
                break;
            }
        }

        assert(cardFound);
    }

    cout << "Shuffle card preservation test passed!" << endl;

    return 0;
}
