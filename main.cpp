#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <cassert>
#include "CardStack.h"

using namespace std;

//labeling the cards with suits and number (ranks)
const char* SUITS[] = {"♥", "◆", "♣", "♠"}; //heart, diamond, club, spade
//if symbol doesn't work 
// const char* SUITS[] = {"HEART", "DIAMOND", "CLUB", "SPADE"};
const char* RANKS[] = {"Null", "Ace", "2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King"};

// Fixed architectural constraints based on project requirements
//2-4 player 
const int max_players = 4; //maximum player is 4 
const int max_hand_size = 10; //maximum card that the player can have (can be 8 but just in case)
// the maximum number of card that the player can have is this combination 
//1+1+1+1+2+2+2+2+3+3+3=21 -> 7 cards to hit 21, if more card, then it will be more than 21
//4+8+9 = 21

//player object with multiple variables/data
struct Player {
    char name[50]; //50 charachters/letters for player's name
    int money; //tracks the total chip stack + total amount 
    int round_count; //tracks each round to make sure every player's round is conducted
    Card hand[max_hand_size]; //player's actual card holding
    int hand_count; // how many cards they have (e.g., the starting number is 2)
    int current_bet_money; //the bet for each round for each player
    bool yes_surrender; // drop out the round if the player's card is bad 
    bool in_game; // true/false state of whether the player wants to continue the game or not 
};


void shuffle_deck(CardStack& deck);
//shuffle the card randomly 
//fill up the cardstack 

int calculate_player_card_score(const Card hand[], int count); 
//counting the total number of the player's card
// ace = 1 for simplicity instead of 11
// determining whether the player is over 21 or not 
//(player name, print card that you have, count the cards to know the starting/ending point of the array, total score)

void display_player_cards(const char* name, const Card hand[], int count, bool isDealerPreview);
//(name of the player or dealer, print card that you have, count the number of card, dealer view)
//dealer view is to show one card up and one card down 

void functionality_test_run();
//check the functionality of the code 

int main() {
    functionality_test_run(); //calling the functionality test fxn 

    srand(static_cast<unsigned int>(time(nullptr)));
	//random number generator -> shuffle the card 

    int tot_players = 0; //variable intializing
    Player players[max_players]; //2-4 plyaers 
    
    Card dealer_card_hand[max_hand_size]; //number of cards that the player can have 
    int dealer_card_hand_count = 0; //variable initializing 

	
	cout << "" << endl; //for looking nice in the terminal 
    cout << "Multi-Player BlackJack Bridge-To-Data Final-Project" << endl; //printing the title of the project 
	cout << "" << endl; //for looking nice in the terminal 

	//checking the number of the player and making sure it's within the condition 
    while (true) {
        cout << "Enter number of participants (2 to 4 players): ";
        cin >> tot_players; //player types the number of players using numbers 
		cin.ignore();
		
        if (tot_players >= 2 && tot_players <= max_players) {
            break; //if the totalplayer is between 2 and 4, then it's good, if not, then jump to the error message 
        }
        cout << "Error, invalid input entered. Restart the game" << endl;
    }

    //giving $50 to each player 
    for (int i = 0; i < tot_players; i++) {
        cout << "Enter username for Player " << (i + 1) << ": ";
        cin.getline(players[i].name, 50); //name of the player (player can choose)
        players[i].money = 50;         // starting money of $50 is given to each player 
        players[i].round_count = 1;     // tracking the counts for the each round 
        players[i].in_game = true; //if the game is still running or not 
    }

    bool game_round_active = true; //true or false state for running the game   

    while (game_round_active) {
        CardStack deck; //fresh stack structure for the new round
        shuffle_deck(deck); //fill and randmoize the deck 

        dealer_card_hand_count = 0; //reset dealer's hand for the new round 
        int active_round_cout = 0; //count how many players are playing in that round 

		//for each player, there will be a check 
		//check to make sure the old cards are gone or set the number of the card to 0 
		//false the surrender state if the player selected surrender in the previous round
		//tracks if each player has more than $0 in their cash deposit 
        for (int i = 0; i < tot_players; i++) {
            players[i].hand_count = 0;
            players[i].current_bet_money = 0;
            players[i].yes_surrender = false;
            if (players[i].money > 0 && players[i].in_game) {
                active_round_cout++; //incriment each round 
            }
        }

		cout << "" << endl;
		cout << "Round Starting ..." << endl; //debugigng purpose and to let the player know where they are at in the game 

        for (int i = 0; i < tot_players; i++) {
            if (players[i].money <= 0 || !players[i].in_game) 
				continue; //if the player doesn't want to play or has less than $0 ...
						  //then skip that player and go to the next player or the next code 

            cout << "Player: " << players[i].name << " | Available Money: $" << players[i].money << endl; //prints the player name with their money deposit 
            
			//incriments by $10 for simplicity -> can be an incriment of $5
            while (true) {
                int bet_input = 0; //variable initialization 
                cout << "Enter Bet ($10, $20, $30, $40, $50) or input 0 to surrender: $";
                cin >> bet_input; //asks the player to type their betting cost in number
		
                if (bet_input == 0) {
                    players[i].yes_surrender = true;
                    players[i].money -= 10; //for simplicity, $10 deduction 
                    cout << "Player surrendered. $5 deduction applied. Balance: $" << players[i].money << "\n";
                    break;
                }
				
				//making sure that the betitng is the multiple of 10 by having % 10 == 0 (remainder of dividing by 10 is 0)
				//the maximum betting is 5000
                if (bet_input % 10 == 0 && bet_input >= 10 && bet_input <= 5000) {
                    if (bet_input <= players[i].money) {
                        players[i].current_bet_money = bet_input;
                        break;
                    } else {
                        cout << "ERROR: Money you typed is more than how much you have. Max allowed stake: $" << players[i].money << endl;
                    }
                } else {
                    cout << "ERROR: Please bet your money in a multiple of 10" << endl;
                }
            }
        }

		//card distributing function 
        try {
			//give the card to the each player until they reaches to 2
			//when they give the card, incirment the card_distribute by 1
            for (int card_distribute = 0; card_distribute < 2; card_distribute++) {
                //for loop for the x number of players 
				for (int i = 0; i < tot_players; i++) {
                    if (players[i].money <= 0 || !players[i].in_game || players[i].yes_surrender) 
						continue; //if the palyer doens't have enough money or doesn't want to play, skip their round and continue the code 
                    players[i].hand[players[i].hand_count++] = deck.pop(); //gets the card and incriment the number of cards they have 
                }
                dealer_card_hand[dealer_card_hand_count++] = deck.pop(); //gets the card and incriment the number of cards they have 
            }

			//go thorugh each player's turn/round 
            for (int i = 0; i < tot_players; i++) {
                if (players[i].money <= 0 || !players[i].in_game || players[i].yes_surrender) continue;

                while (players[i].hand_count < max_hand_size) {
					cout << "" << endl;
                    cout << " Player's Turn: " << players[i].name << endl; //prints whose turn it is 
                    display_player_cards("Dealer Preview", dealer_card_hand, dealer_card_hand_count, true); //shows the dealer's first card and hide the second card 
                    display_player_cards(players[i].name, players[i].hand, players[i].hand_count, false); //display the card of the player on the terminal 

                    int currentScore = calculate_player_card_score(players[i].hand, players[i].hand_count); //calcualtes the total number that the player has 
                    if (currentScore >= 21) { //if the current score is 21 or more ... 
                        if (currentScore == 21)  //if the current score is 21 
							cout << "Max limit hit: 21!" << endl; 
                        else //if the current score is more than 21 
							cout << "More than 21, ROUND ENDED!" << endl;
                        break;
                    }

                    cout << "Action selection choice (1: HIT, 2: STAND): "; 
					//hit means to get a card
					//stand means to not get the card and finish the round 
                    int action; //player will input the number to determine their action 
                    cin >> action; //player types the integer to choose their action 

                    if (action == 1) {
                        players[i].hand[players[i].hand_count++] = deck.pop(); //gets a card 
                    } else {
                        break; 
                    }
                }
            }

			//dealer's round 
            cout << "" << endl;
 		    cout << "Dealer's round starting ...." << endl;
            
			//making sure that the dealer's card doesn't exceed 10 or the max_hand_size
            while (dealer_card_hand_count < max_hand_size) {
                int dealer_sum = calculate_player_card_score(dealer_card_hand, dealer_card_hand_count); //finds the sum of the dealer's card number 
                
				//hardcoded for simplicity 
				//if the dealer's total is more than 16, then stand or don't pick another card 
				if (dealer_sum > 16) {
                    break; 
                }
				//if the dealer total is less than 16, then it will automatically draw a card 
                cout << "Dealer's total is " << dealer_sum << endl;
				cout << "Drawing a card..." << endl;
                dealer_card_hand[dealer_card_hand_count++] = deck.pop(); //adds another card to the dealer's hand 
            }

			//after each round finishes 
			//calculates the sum and finds the winner 
			int final_dealer_sum = calculate_player_card_score(dealer_card_hand, dealer_card_hand_count);
			cout << "" << endl;
			cout << "" << endl;
            cout << "Final Round | Finding the Winner of the Round..." << endl;
			cout << "" << endl;
			cout << "Dealer's card and total sum" << endl;
            display_player_cards("Dealer Total Score is : ", dealer_card_hand, dealer_card_hand_count, false);

			//loop the code for each player 
            for (int i = 0; i < tot_players; i++) {
                if (players[i].money <= 0 || !players[i].in_game) 
					continue; 
				
				cout << "--------------------------------------------------------------------------------------------" << endl;
			   cout << "" << endl;
               cout << "Total Number for: " << players[i].name << endl;
			   cout << "" << endl;
				if (players[i].yes_surrender) {
					cout << "Player surrendered..." << endl;
					cout << "" << endl;
				} else {
					display_player_cards(players[i].name, players[i].hand, players[i].hand_count, false);
					int final_player_sum = calculate_player_card_score(players[i].hand, players[i].hand_count);

					//Check if the player busted first
					if (final_player_sum > 21) {
						cout << "Result: PLAYER BUSTED! LOST THE ROUND! | Account deducted -$" << players[i].current_bet_money << endl;
						cout << "" << endl;
						players[i].money -= players[i].current_bet_money;
						
					//If player didn't bust, check if the dealer busted
					} else if (final_dealer_sum > 21) {
						cout << "Result: DEALER BUSTED! YOU WON THE ROUND! | Account credited +$" << players[i].current_bet_money << endl;
						cout << "" << endl;
						players[i].money += players[i].current_bet_money;
						
					// Both are 21 or less: Check if player score is greater than dealer score
					} else if (final_player_sum > final_dealer_sum) {
						cout << "Result: YOU WON! (Score: " << final_player_sum << " vs Dealer: " << final_dealer_sum << ") | Account credited +$" << players[i].current_bet_money << endl;
						cout << "" << endl;
						players[i].money += players[i].current_bet_money;
						
					//Both are 21 or less: Check if dealer score is greater than player score
					} else if (final_dealer_sum > final_player_sum) {
						cout << "Result: DEALER WON! (Dealer: " << final_dealer_sum << " vs Score: " << final_player_sum << ") | Account deducted -$" << players[i].current_bet_money << endl;
						cout << "" << endl;
						players[i].money -= players[i].current_bet_money;
						
					//Both scores are equal and 21 or less
					} else {
						cout << "Result: TIE PUSH! | No money change" << endl;
						cout << "" << endl;
					}
				}

                // Check each player's bankruptcy 
                if (players[i].money <= 0) {
                    cout << "MONEY WARMING: " << players[i].name << " balance deducted ($" << players[i].money << "). Profile disqualified.\n";
					cout << "" << endl;
				} else {
                    players[i].round_count++; 
                }
            }

			//error function for debugging purpose 
        } catch (const EmptyDeckException& e) {
            cerr << "error exception: " << e.what() << "\n";
            break;
        }


		//checking each player whether they want to continue the game or not 
		//prints the player's name and the current money 
		//checks whether they want to continue the game or not 
        cout << "Each Player Info... " << endl;
		cout << "" << endl;

		//loop for each player 
		//if the player's money is less than $0, automatically leave the game
        for (int i = 0; i < tot_players; i++) {
            if (players[i].money <= 0 || !players[i].in_game) {
                players[i].in_game = false;
                continue;
            }

            cout << "Player: " << players[i].name << "Balance: $" << players[i].money << " => Continue playing next round? (1: YES, 2: NO): ";
            int userChoice = 0;
            cin >> userChoice;
            if (userChoice != 1) {
                players[i].in_game = false;
            }
        }


        bool continue_game = false;
        for (int i = 0; i < tot_players; i++) {
            if (players[i].in_game && players[i].money > 0) {
                continue_game = true;
            }
        }
        if (!continue_game) {
            game_round_active = false;
        }
    }


	//documenting results into the txt file 
    ofstream recordFile;
    recordFile.open("blackjack_final_records.txt", ios::app);
    if (recordFile.is_open()) {
        recordFile << "GAME RECORD" << endl;
        for (int i = 0; i < tot_players; i++) {
            recordFile << "Player Name: " << players[i].name 
                       << " | Total Survival Rounds: " << (players[i].round_count - 1)
                       << " | Final Balance: $" << players[i].money << "\n";
        }
        recordFile << "\n\n";
        recordFile.close(); 
	}		
    return 0;
}

//shuffling the card function 
void shuffle_deck(CardStack& deck) {
    Card temporaryBuffer[52]; //52 empty card strcutre or empty temporary array 
    int index = 0;
	
	//s < 4 for each suit: hearts, diamonds, clubs, spades
	//r < 13 for each card rank : ace through king 
	//4 x 13 to 52 different cards in sequential order 
    for (int s = 0; s < 4; s++) {
        for (int r = 1; r <= 13; r++) {
            temporaryBuffer[index].suit = SUITS[s];
            temporaryBuffer[index].rankName = RANKS[r];
            
			//ACE card = 1 for simplicity 
            if (r == 1) temporaryBuffer[index].points = 1; 
            else if (r >= 10) temporaryBuffer[index].points = 10;
            else temporaryBuffer[index].points = r;
            
            index++;
        }
    }
	
	//shuffling/randomizing an array of 52 cards using O(n) complexity
	//index i swaps with the randomly chosen card at index j using swapTemp for no overwritting data
	//randomly chosen card position is loced into position i 
    for (int i = 51; i > 0; i--) { //loop starts every last card index of the deck (51)
        int j = std::rand() % (i + 1); //random index from 0<= j <= i
        Card swapTemp = temporaryBuffer[i];
        temporaryBuffer[i] = temporaryBuffer[j];
        temporaryBuffer[j] = swapTemp;
    }
	
	//after the shuffling is complete, it uses the stack layer O(1)
    for (int i = 0; i < 52; i++) {
        deck.push(temporaryBuffer[i]);
    }
}

//calculating the sum of the card that each player has 
int calculate_player_card_score(const Card hand[], int count) {
    int sumValue = 0;
    for (int i = 0; i < count; i++) {
        sumValue += hand[i].points;
    }
    return sumValue;
}

//visual representation on the terminal 
void display_player_cards(const char* name, const Card hand[], int count, bool isDealerPreview) {
    if (count == 0) return;

    const char* RED_COLOR   = "\033[1;31m";
    const char* BLUE_COLOR  = "\033[1;34m"; 
    const char* RESET_COLOR = "\033[0m";

    for (int i = 0; i < count; i++) {
        cout << "┌───────┐ ";
    }
    cout << "\n";

    for (int i = 0; i < count; i++) {
        if (isDealerPreview && i == 0) {
            cout << "│" << BLUE_COLOR << "* * * " << RESET_COLOR << "│ ";
            continue;
        }

        bool isRed = (hand[i].suit[0] == 'H' || hand[i].suit[0] == 'D');
        cout << "│";
        if (isRed) cout << RED_COLOR;

        if (hand[i].rankName[0] == '1' && hand[i].rankName[1] == '0') {
            cout << hand[i].rankName << "     ";
        } else {
            cout << hand[i].rankName[0] << "      ";
        }

        if (isRed) cout << RESET_COLOR;
        cout << "│ ";
    }
    cout << "\n";

    for (int i = 0; i < count; i++) {
        if (isDealerPreview && i == 0) {
            cout << "│" << BLUE_COLOR << "  * * " << RESET_COLOR << "│ ";
            continue;
        }

        bool isRed = (hand[i].suit[0] == 'H' || hand[i].suit[0] == 'D');
        cout << "│   ";
        if (isRed) cout << RED_COLOR;

        if (hand[i].suit[0] == 'H') cout << "H";
        else if (hand[i].suit[0] == 'D') cout << "D";
        else if (hand[i].suit[0] == 'C') cout << "C";
        else cout << "S";

        if (isRed) cout << RESET_COLOR;
        cout << "   │ ";
    }
    cout << "\n";

    for (int i = 0; i < count; i++) {
        if (isDealerPreview && i == 0) {
            cout << "│" << BLUE_COLOR << "  * * *" << RESET_COLOR << "│ ";
            continue;
        }

        bool isRed = (hand[i].suit[0] == 'H' || hand[i].suit[0] == 'D');
        cout << "│";
        if (isRed) cout << RED_COLOR;

        if (hand[i].rankName[0] == '1' && hand[i].rankName[1] == '0') {
            cout << "     " << hand[i].rankName;
        } else {
            cout << "      " << hand[i].rankName[0];
        }

        if (isRed) cout << RESET_COLOR;
        cout << "│ ";
    }
    cout << "\n";

    for (int i = 0; i < count; i++) {
        cout << "└───────┘ ";
    }
    cout << "\n";

    if (isDealerPreview) {
        int visibleScore = 0;
        for (int i = 1; i < count; i++) {
            visibleScore += hand[i].points;
        }
        cout << "Visible Card Score Total: " << visibleScore << " + [Hidden Card Block]"<< endl;
    } else {
        cout << "Cumulative Card Score Total: " << calculate_player_card_score(hand, count) << endl;
    }
}


//test some cases before starting the game
void functionality_test_run() {
    cout << "testing all cases before running the game..." << endl;
	cout << "" << endl;

    CardStack verificationStack;
    Card testCard1 = {"Spades", "Ace", 1};
    Card testCard2 = {"Diamonds", "King", 10};

    verificationStack.push(testCard1);
    verificationStack.push(testCard2);
    assert(verificationStack.size() == 2);

    Card processingNode1 = verificationStack.pop();
    assert(processingNode1.points == 10); // checks LIFO constraints match order structures

    Card processingNode2 = verificationStack.pop();
    assert(processingNode2.points == 1);
    assert(verificationStack.isEmpty() == true);

    bool safetyTrapTripped = false;
    try {
        verificationStack.pop(); // forced fault injection point
    } catch (const EmptyDeckException& e) {
        safetyTrapTripped = true;
    }
    assert(safetyTrapTripped == true);

}