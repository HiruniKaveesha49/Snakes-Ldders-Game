#include <iostream>
#include <cstdlib>
#include <ctime>
#include <map>
#include <vector>
#include <string>
using namespace std;

int rollDice(){
	return rand()%6 + 1;
}

int checkSaL (int pos, const map<int, int>& board){
	if (board.count(pos)){
		if (pos < board.at(pos)){
			cout << "Climbed a ladder to " << board.at(pos) << "!\n";
		}
		else {
			cout << "Bitten by a snake down to " << board.at(pos) << "!\n";
		}
		return board.at(pos);
	}
	return pos;
}

void playGame (vector<string> players, bool computerPlays) {
	map<int, int> SaL;
	SaL.insert(make_pair(5, 50));
	SaL.insert(make_pair(21, 42));
	SaL.insert(make_pair(55, 86));
	SaL.insert(make_pair(78, 99));
	SaL.insert(make_pair(25, 62));
	SaL.insert(make_pair(23, 1));
	SaL.insert(make_pair(74, 48));
	SaL.insert(make_pair(91, 72));
	SaL.insert(make_pair(98, 3));
	SaL.insert(make_pair(34, 9));
	
	
	vector<int> positions(players.size(), 0);
	vector<bool> entered(players.size(), false);
	int turn = 0; 
	
	while (true){
		cout << players[turn] << "'s turn.";
		
		if (positions[turn] == 0){
			cout << "(Waiting to enter the board)\n";
		} 
		else {
			cout << "Current position: " << positions[turn] << "\n";
		}
		
		if (computerPlays && players[turn] == "Computer"){
			cout << "Computer is rolling the dice...\n";
		}
		else{
			cout << "Press 'r' t roll the dice: ";
			char input;
			cin >> input;
			if (input != 'r') continue;
		}
		
		int dice = rollDice();
		cout << players[turn] << " rolled a " << dice << "!\n";
		
		if (!entered[turn]){
			if (dice == 1 || dice == 6){
				entered[turn]=true;
				positions[turn]=1;
				cout << players[turn] << " enters the board at square 1!\n\n";
			}
			else{
				cout << players[turn] << " needs a 1 or 6 to enter. Turn skipped.\n\n";
			}
		}
		else {
			if (positions[turn] + dice <=100){
				positions[turn] += dice;
				positions[turn] = checkSaL(positions[turn], SaL);
			}
			else{
				cout << "Roll exceeds 100, try again next turn. \n";
			}
			
			cout << players[turn] << " is no on square " << positions[turn] << "\n\n";
			
			if (positions[turn] == 100){
				cout << "Congratulations!!! " << players[turn] << " wins the game!\n";
				break;
			}
		}
		
		turn = (turn + 1) % players.size();
	}
}

int main(){
	srand(time(0));
	
	cout << "Welcome to Snakes and Ladders!\n";
	cout << "Select gme mode: \n";
	cout << "1. Single Player\n";
	cout << "2. Player vs Computer\n";
	cout << "3. Multiplayer (2 Players)\n";
	cout << "Enter choice (1-3): ";
	
	int choice;
	cin >> choice;
	
	if (choice == 1){
		vector<string> players;
		players.push_back("Player");
		playGame(players, false);
	}
	else if (choice == 2){
		vector<string> players;
		players.push_back("Player");
		players.push_back("Computer");
		playGame(players, true);
	}
	else if (choice == 3){
		string name1, name2;
		cout << "Enter name for Player 1: ";
		cin >> name1;
		cout << "Enter name for Player 2: ";
		cin >> name2;
		vector<string> players;
		players.push_back(name1);
		players.push_back(name2);
		
		playGame(players, false);
	}
	else{
		cout << "Invalid choice. Exiting. \n";
	}
	
	return 0;
}
