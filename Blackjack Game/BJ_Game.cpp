#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <ctime>
#include <string>


//CREATING A CARD STRUCTURE
struct Card {
	std::string suit;
	std::string rank;
};

 

//FUNCTION TO CONVERT STRING TO INT
int toInt(const std::string& s) {
	int num = 0;
	for (char ch : s) {
		if (isdigit(ch)) {
			num = num * 10 + (ch - '0');
		}
	}
	return num;
}
//CONVERTING STRING TO INT VALUE FOR CALCULATING HAND TOTAL
int cardValue(const Card& card) {
	if (card.rank == "A") return 11;
	if (card.rank == "K" || card.rank == "Q" || card.rank == "J") return 10;
	return toInt(card.rank);
}
//CALCULATING TOTAL VALUE OF A HAND
int calculateHand(const std::vector<Card>& hand) {
	int total = 0;
	int aces = 0;
	for (const Card& card : hand) {
		total += cardValue(card);
		if (card.rank == "A") aces++;
	}
	while (total > 21 && aces > 0) { // IF ACES AND TOTAL > 21, REDUCE TOTAL BY 10
		total -= 10;
		aces--;
	}
	return total;
}




//CREATING A DECK OF CARDS
std::vector<Card> createDeck() {
	std::vector<Card> deck;
	std::vector<std::string> suits = { "Hearts", "Diamonds", "Clubs", "Spades" };
	std::vector<std::string> ranks = { "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A" };
	//COMBINING SUITS AND RANKS TO FORM A DECK
	for (const std::string& suit : suits) {
		for (const std::string& rank : ranks) {
			deck.push_back({ suit, rank });
		}
	}
	return deck;
}


//SHUFFLING THE DECK
void shuffleDeck(std::vector<Card>& deck) {
	random_shuffle(deck.begin(), deck.end());
}


//DISPLAYING HAND
void printHand(const std::vector<Card>& hand, bool hideFirstCard = false) {
	for (int i = 0; i < hand.size(); ++i) {
		if (i == 0 && hideFirstCard) {
			std::cout << "Hidden Card" << std::endl;
		}
		else {
			std::cout << hand[i].rank << " of " << hand[i].suit << std::endl;
		}
	}
}






//MAIN GAME LOOP
int main() {
	srand(time(0));
	int credits = 1000;

	std::cout << " /// Welcome to Blackjack! ///\n";

	while (credits > 0) {
		std::vector<Card> deck = createDeck();
		shuffleDeck(deck);

		std::cout << "\nYou have " << credits << " credits." << std::endl;
		std::cout << "Enter your bet: ";
		int bet;
		std::cin >> bet;

		if (bet <= 0 || bet > credits) {
			std::cout << "Invalid bet amount. Try again." << std::endl;
			continue;
		}


		//DECLARING THREE HANDS: PLAYER, DEALER, SPLIT
		std::vector<Card> playerHand;
		std::vector<Card> dealerHand;
		std::vector<Card> splitHand;
		bool split = false;
		bool playerBurst = false;
		bool pass = false;


		// PLACING THE CARDS TO PLAYER AND DEALER HANDS
		playerHand.push_back(deck.back()); deck.pop_back();
		dealerHand.push_back(deck.back()); deck.pop_back();
		playerHand.push_back(deck.back()); deck.pop_back();
		dealerHand.push_back(deck.back()); deck.pop_back();


		//PRINTING TOTAL BLACKJACK SCORE TO THE CONSOLE
		std::cout << "\nYour Hand:\n";
		printHand(playerHand);
		std::cout << "Total: " << calculateHand(playerHand) << "\n\n";
		std::cout << "Dealer's Hand:\n";
		printHand(dealerHand, true);

		//CHECKING IF PLAYER CAN SPLIT
		bool canSplit = (playerHand[0].rank == playerHand[1].rank);

		//PLAYER'S TURN
		char choice; //HIT(H), STAND(S), SPLIT(P), DOUBLE DOWN(D), PASS(X)

		while (true) {
			std::cout << "\nChoose an action: (H)it, (S)tand, s(P)lit, (D)ouble Down, (X)Pass: ";
			std::cin >> choice;
			choice = toupper(choice); //CONVERTING PLAYERS INPUT TO UPPERCASE FOR EASY COMPARISON


			//PASS OPTION FOR SPLIT HANDS
			if (choice == 'H') {
				playerHand.push_back(deck.back()); deck.pop_back();
				std::cout << "\nYou drew: " << playerHand.back().rank << " of " << playerHand.back().suit << std::endl;
				std::cout << "Total: " << calculateHand(playerHand) << "\n";

				if (calculateHand(playerHand) > 21) {
					std::cout << "You busted!" << std::endl;
					playerBurst = true;
					break;
				}

			}

			//STAND OPTION
			else if (choice == 'S') {
				break;
			}


			//SPLIT OPTION
			else if (choice == 'P' && canSplit) {
				split = true;

				splitHand.push_back(playerHand[1]);
				playerHand.pop_back();

				//DEALING NEW CARD TO EACH HAND
				playerHand.push_back(deck.back()); deck.pop_back();
				splitHand.push_back(deck.back()); deck.pop_back();
				//DISPLAYING BOTH HANDS
				std::cout << "\n--- Split Hands Created ---\n";
				std::cout << "\nFirst Hand:\n";
				printHand(playerHand);
				//CALCULATING AND DISPLAYING TOTALS
				std::cout << "Total: " << calculateHand(playerHand) << "\n";
				std::cout << "\nSecond Hand:\n";
				printHand(splitHand);
				std::cout << "Total: " << calculateHand(splitHand) << "\n";
				break;
			}


			//DOUBLE DOWN OPTION
			else if (choice == 'D') {
				int handTotal = calculateHand(playerHand);
				if (handTotal == 9 || handTotal == 10 || handTotal == 11) {
					bet *= 2;
					std::cout << "Double down! Your new bet is: " << bet << std::endl;

					playerHand.push_back(deck.back()); deck.pop_back();
					std::cout << "\nYou drew: " << playerHand.back().rank << " of " << playerHand.back().suit << std::endl;

					break;
				}
				else {
					std::cout << "You can only double down with a total of 9, 10, or 11.\n";
				}

			}

			//PASS OPTION
			else if (choice == 'X') {
				pass = true;
				break;
			}
			else {
				std::cout << "Invalid choice. Try again.\n";
			}
		}
		//IF PLAYER PASSES
		if (pass) {
			std::cout << "You passed Dealer takes half of your bet.\n";
			credits -= bet / 2;
			continue;
		}
		//IF PLAYER BURSTS
		if (playerBurst) {
			credits -= bet;
			continue;
		}



		//DEALER PLAYS
		std::cout << "\n--- Dealer's turns ---\n";
		printHand(dealerHand);
		int dealerTotal = calculateHand(dealerHand);
		std::cout << "Dealer Total: " << dealerTotal << std::endl;



		// DEALER HITS UNTIL 17 OR MORE
		while (dealerTotal < 17) {
			dealerHand.push_back(deck.back()); deck.pop_back();
			std::cout << "Dealer Draws: " << dealerHand.back().rank << " of " << dealerHand.back().suit << std::endl;

			dealerTotal = calculateHand(dealerHand);
			std::cout << "Dealer Total: " << dealerTotal << std::endl;
		}



		//FINAL RESULTS
		int playerTotal = calculateHand(playerHand);

		std::cout << "\n--- Final Results ---\n";
		std::cout << "Your Total: " << playerTotal << std::endl;
		std::cout << "Dealer Total: " << dealerTotal << std::endl;


		//DETERMINING WINNER
		if (dealerTotal > 21 || playerTotal > dealerTotal) {
			std::cout << "You win!" << std::endl;
			credits += bet; //ADDING WON BET TO PLAYERS CREDIT
		}
		else if (playerTotal == dealerTotal) {
			std::cout << "Tie! Bet returned.\n";
		}
		else {
			std::cout << "Dealer wins.\n";
			credits -= bet; //SUBTRACTING LOST BET FROM PLAYERS CREDIT
		}
	}

	//GAME OVER MESSAGE
	std::cout << "\nNo credits available. Game Over!\n";
	return 0;

}


