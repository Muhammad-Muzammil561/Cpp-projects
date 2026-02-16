//----------TicTacToe Project-----------

#include <iostream>
#include <vector>
#include <ctime>
using namespace std;
//		---------INPUT MANAGER WILL HANDLE ALL INPUTS-------
class InputManager { 
	public:
//		--------WILL TAKE THE INPUT3 INT A SPECIFIC RANGE----------
		int takeNumberInput(const int startingRange,const  int endingRange) {
			int input;
			cin >> input;
			
			while(cin.fail() || input < startingRange || input > endingRange) {
				cin.clear();
				cin.ignore(10000000, '\n');
				cout << "Please enter a valid number: ";
				cin >> input;
				cout << endl;
			}
			return input;
		}
//		---------WILL TAKE THE VALUE IF THE INPUT MATCHED ATLEAST ONE THE VARIABLE------
		template <typename T>
		T takeEqualityInput(const T letter1, const T letter2){
			T input;
			cin >> input;
			
				while(cin.fail() || (input != letter1 && input != letter2) ) {
				cin.clear();
				cin.ignore(10000000, '\n');
				cout << "Invalid Input. Please enter again: ";
				cin >> input;
			}
			return input;
		}
};

class Board{
	public:
//		-------PRINTES THE HORIZONTAL LINES------
		void printBoardBase() {
			for(int i = 0; i <= 23; i++) {
				cout << "-";
			}
			cout << endl;
		}
//		-------PRINTES THE VIRTICAL LINES--------
		void printBoardLines(const vector <char>& Characters, int& index) {
			string space = "   ";
			
			for (int k = 0; k <= 2; k++) {
				for(int i = 0; i <= 2; i++) {	// 		 |    |    
					if (k == 1) {
						cout << space << Characters[index] << space;
						if (i <= 1) {
							cout << "|";
						}
						index++; 
					} 
					else {
						cout << space << space;
						if (i <= 1) {
							cout << " |";
						}
					}
				}
				cout << endl;
			}
		}
//		--------WILL DISPLAY A COMPLETE BOARD
		void displayBoard( const vector<char>& Characters) {

			cout << endl;
			int index = 0;
			
			for (int j = 0; j < 3; j++) {
				printBoardLines(Characters, index);
				if (j < 2){
					printBoardBase();
				}	
			}
		}
};
//					ABSTRACT CLASS(PLAYER)
class Player {
	protected:
		int placeValue;
		
	public:
		virtual void checkCharacters(const vector <char>& Characters, char s1,char s2){
		}
		virtual int takeValue() = 0;
		virtual ~Player() {}
};
//							INHERITED CLASS(FROM PLAYER)
class HumanPlayer : public Player {
	public:
		InputManager in;
		
		int takeValue() override {
			cout << "\nPlease enter the position.\n";
			cout << "Enter: ";
			placeValue = in.takeNumberInput(1, 9);
			return placeValue;
		}
		
		~HumanPlayer(){
		}
		
};
//							INHERITED CLASS(FROM PLAYER)
class AIPlayer : public Player {
	private:
		vector <char> numbers;
		
	public:
		void checkCharacters (const vector <char>& Characters, char sign1,char sign2) override {
			numbers.clear();
//					FILTER THE VECTOR
			for (char c : Characters) {
				if (c != sign1 && c != sign2) { 
					numbers.push_back(c); 		//	WILL TAKE ONLY NUMBERS
				}
			}
		}
//					WILL TAKE RANDOM VALUE
		int takeValue() override {	
			int idx = rand() % numbers.size(); // WILL GAVE A RANDOM INDEX
			placeValue = numbers[idx] - '0';
			return placeValue;
		}
		
		~AIPlayer(){	// DESTRUCTOR
		}
};

class Game {
	private:
            //STATIC VARIABLES FOR CALCULATING SCORE
		static int score1;
		static int score2;
		static int tie;
		
	protected:
		char sign1, sign2;
		vector <char> gameCharacters;
		
	public:
		InputManager inp;
//		------WILL CHECK THE WINNING PLAYER--------
		void checkPositions(int end, string player,bool& isGameEnded) {	// THIS WILL CHECK IF THE MARKS MATCHED
//				----WINNING LOGIN----
			if(((gameCharacters[0] == gameCharacters[1])&&(gameCharacters[0] == gameCharacters[2]))
			    || ((gameCharacters[0] == gameCharacters[4])&&(gameCharacters[0] == gameCharacters[8]))
			    || ((gameCharacters[0] == gameCharacters[3])&&(gameCharacters[0] == gameCharacters[6]))
			    || ((gameCharacters[2] == gameCharacters[5])&&(gameCharacters[2] == gameCharacters[8]))
		        || ((gameCharacters[6] == gameCharacters[7])&&(gameCharacters[7] == gameCharacters[8]))
		        || ((gameCharacters[2] == gameCharacters[4])&&(gameCharacters[2] == gameCharacters[6]))
		        || ((gameCharacters[3] == gameCharacters[4])&&(gameCharacters[3] == gameCharacters[5]))
		        || ((gameCharacters[1] == gameCharacters[4])&&(gameCharacters[1] == gameCharacters[7]))) {

				cout << player << " won the game\n";
				
				if (player == "Player 1"){
					score1 ++;
				}
				else if(player == "Player 2" || player == "AI"){
					score2 ++;
				}
				
				isGameEnded = true;
			}
			else if (end == 8){
				cout << "It's a tie.\n";
				tie++;
				isGameEnded = true;
			}
		}
//		-------IF THE MARK EXIST IT WILL TAKE THE VALUE AGAIN--------
		void checkMark(int& position, int index) {
			if(gameCharacters[index] == sign1 || gameCharacters[index] == sign2) { // IF MARK EXIST NOTHING WILL HAPPENS
			
				while(gameCharacters[index] == sign1 || gameCharacters[index] == sign2) {
					cout << "This position is already marked. Please enter another position.\n";
					cout << "Please enter a valid number: ";
					position = inp.takeNumberInput(1, 9);
					index = position - 1;
				}

			}
		}
//		-------WILL DISPLAY THE SCORE--------
		static void displayScore(bool isAIWorking){
			
			cout << "+---------------------+\n";
			cout << "|      SCORE BOARD    |\n";
			cout << "+---------------------+\n";
			cout << "Player 1 : ";
			if (isAIWorking){
				cout << " AI  \n" ;
			}
			else{
				cout << "Player 2  \n";
			}
			cout << "     " << score1 << "      " << score2 << endl;
			cout << "\nTie: " << tie << endl;
		}
//		-----WILL REST THE SCORE-----
		static void resetScore(){
			score1 = 0;
			score2 = 0;
			tie = 0;
			cout << "\nReset Complete\n";
		}
		~Game(){
		}
};

int Game::score1 = 0;
int Game::score2 = 0;
int Game::tie = 0;

class TicTacToe : public Game {
	private:
		
		int position, index;
		char symbol;
		bool isGameEnded = false;
		string playerName;
		bool isAIWorking = false;
		
		Player* P1 = new HumanPlayer;
		Player* P2 = new HumanPlayer;
		Player* AI = new AIPlayer;
		Board bd;
		
	public:
//			-----CONSTRUCTOR WILL INITIALIZE THE VARIABLE--------
		TicTacToe(char s1, char s2) {
			
			sign1 = s1;
			sign2 = s2;
			isGameEnded = false;
			gameCharacters = {'1','2','3','4','5','6','7','8','9'};
			bd.displayBoard(gameCharacters);
		}
//			------WILL ACTIVATE THE AI MODE------
		void aiModeOn() {
			isAIWorking = true;
		}
		
		void displayPlayerName(string player) {	// MESSAGE TO PLAYER TRUN
			cout << "\nIt's turn of "<< player <<".\n";
		}
//			-----WILL CHANGE THE CHARACTER IN THE VECTOR--------
		void changeCharacter(string player,const int idx) {	
			
			if (player == "Player 2" || player == "AI") {
				symbol = sign2;
			} 
			else {
				symbol = sign1;
			}
			
			gameCharacters[idx] = symbol;
		}
		
//			-----------MAIN LOGIC---------
		void playGame() {
			
			for (int i = 0; i < 9; i++) {
//			------CONDITIONS FOR PLAYERS; YURN
				if (i % 2 == 0) {
					
					playerName = "Player 1";
					displayPlayerName(playerName);
					position = P1->takeValue();
				}
				else{
					if (!isAIWorking) {
					
						playerName = "Player 2";
						displayPlayerName(playerName);
						position = P2->takeValue();
					}
					else{
						
						playerName = "AI";
						displayPlayerName(playerName);
						AI -> checkCharacters(gameCharacters, sign1, sign2);
						position = AI->takeValue();
					}
				}
				
				index = position - 1;
				
				checkMark(position, index); // CHECK THE MARK
				changeCharacter(playerName, index); // chANGE THE MARK
				bd.displayBoard(gameCharacters);// DISPLAY THE BOARD
				checkPositions(i, playerName, isGameEnded);
				
				if (isGameEnded) {
					displayScore(isAIWorking);
					break;
				}
			}	
		}
//					DESTRUCTOR WILL DELETE THE POINTER
		~TicTacToe() {	
			delete(P1);
			delete(P2);
			delete(AI);
		}
};

class Menu{
	
	private: 
		vector<char> letters = {'$', '%' , '@', '?', '#', '&', '+'} ;
		InputManager in;
		int optionNumber;
		char sign;
		
	public:
//			-----WILL DISPLAY THE LIST OF SYMBOLS------
		void displayList(){
			cout << "-------|SIGNS|-------\n";
			
			for (int i = 0; i < letters.size(); i++){
				cout << i + 1 << ". ";
				if (i < letters.size()){
					cout << letters[i] << endl;
				}
			}
			cout << letters.size() + 1 <<". Default values.\n";
		}
//			-------WILL GAVE THE USER A VALID SYMBOL-------
		char selectCharacter(int player,const char& n){
			cout << "\n\tPLayer " << player << endl;
			cout << "Choose a sign.\n";
			displayList();
			cout << "Please the sign number: ";
			optionNumber = in.takeNumberInput(1, 8);
			
//			------WILL CHECK IF THE SYMBOL AVALIBLE OR NOT------
			if (optionNumber <= letters.size() && letters[optionNumber - 1] == n){
				while (optionNumber <= letters.size() && letters[optionNumber - 1] == n){
					cout <<"Please enter a valid number: ";
					optionNumber = in.takeNumberInput(1, 8);
				}
			}
			if (optionNumber <= letters.size() ){
				sign = letters[optionNumber - 1];
			}
			else if(optionNumber == letters.size() + 1){
				cout << "Default value selected.\n";
				
				if(player == 1){
					sign = 'X';
				}
				else {
					sign = '~';
				}
			}
			return sign;
		}
		~Menu(){
		}
};

int main() {
	Menu menu;
	InputManager in;
	string command;
	char sign1, sign2;
	int modeNumber;
//		SEED FOR RANDOM NUMBERS
	srand(time(NULL));
//		DEFAULT SETTTINGS OF MENU
	int menuNumber = 1;
	int OptionNumber = 2;
	bool isFirstTurn = true;
//		STARTING OF MAIN PROGRAM
	cout << "\tTikTacToe\n\n";
	do{
//		-------------MENU OF THE PROGRAM---------------------------
// 			----WILL RUN ONLY IF GAME IS PLAYED ONCE----
		if ( OptionNumber == 2){	// MENU OPTION (2)
			if (!isFirstTurn){	
				cout << "-----Menu-----\n";
				cout <<"1. Change Mode \n2. Change Characters \n3. Reset Score\n[1/2/3]:";
				menuNumber = in.takeNumberInput(1, 3);
			}
//			------MODE SELECTION---------
			if (menuNumber == 1){
				cout << "\nSelect One Mode.\n";
				cout << "1. Player vs. AI\n2. Player vs. Player\n";
				cout << "[1/2]: ";
				modeNumber = in.takeEqualityInput<int>(1, 2);
				if (modeNumber == 1){
					cout << "\nPlayer vs. AI mode selected.\n";
				}
				else if (modeNumber == 2){
					cout << "\nPlayer vs. Player mode selected.\n";
				}
			}
//			------WILL CHANGE THE SIGNS--------
			if (menuNumber == 2 || menuNumber == 1){
				sign1 = menu.selectCharacter(1, ' ');
				if (modeNumber == 2){
					sign2 = menu.selectCharacter(2, sign1);
				}
				else if (modeNumber == 1){
					sign2 = '~';
				}
			}
//			------RESET THE SCORE-----------
			else if(menuNumber == 3){
				Game::resetScore();
			}
		}
//		------MODES SETTINGS----------		
		switch(modeNumber) {
	//				PLAYER VS PLAYER
			case 2:{
				cout << " Player 1: " <<  sign1 << " \n";
				cout << " Player 2: " <<  sign2 << " \n\n";
				cout << "You have to enter the position number.\n\n";
//				-------CREATING OBJECT-------
				TicTacToe t(sign1, sign2);
				t.playGame();  
				break;
			}
//				PLAYER VS AI 
			case 1:{
				cout << "You have to enter the position number.\n\n";
				 
				cout << " Players's symbol: " <<  sign1 << " \n";
				cout << " AI sybmol: " <<  sign2 << " \n\n";
//				-----CREATING OBJECT--------
				TicTacToe t(sign1, sign2);
				t.aiModeOn();
				t.playGame();
				
			}
		}
		cout << "Do you want to play more?\n[yes/no]: ";
		command = in.takeEqualityInput<string>("yes", "no");

		if (command == "yes") {
			cout << "\nOkay. let's go!\n\n";
		}
		cout << "1. Continue Playing \n2. Menu\n[1/2]:";
		
		OptionNumber = in.takeEqualityInput<int>(1, 2);
		isFirstTurn = false;
		
	}while(command != "no");

	cout << "Game Ended successfuly.";
}