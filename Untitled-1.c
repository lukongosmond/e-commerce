#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
#include<time.h>
char board[6][7];
int ROWS=6;
int COLS=7;
void initializeBoard(){
	for(int i = 0;i < 6;i++){
		for(int j = 0;j < 7;j++){
			board[i][j] = '-';
		}
	}
}

bool isValidMove(int col){
	if(col>=0 && col<7){
		return true;
	}
	else{
		return false;
	}
}

void makeMove(int col,char symbol){
	int row;
	for(int row=5 ; row >= 0 ;row--){
		if(board[row][col] == '-'){
			board[row][col] = symbol;
			break;
		}
	}
}

bool isBoardFull(){
	int count=0;
	for(int i = 0;i < ROWS;i++){
		for(int j = 0;j < COLS; j++){
			if(board[i][j] != '-'){
				count++;
			}
		}
	}
	if(count == 42){
		return true;
	}
	else{
		return false;
	}
}

bool checkWin(char symbol){
	int row,col;
	for(row=0;row<ROWS;row++){
		for(col=0;col<COLS-3;col++){
			if(board[row][col] == symbol && board[row][col+1] == symbol && board[row][col+2]==symbol &&  board[row][col+3]==symbol){
				return true;
			}
		}
	}
	for(row=0;row<ROWS-3;row++){
		for(col=0;col<COLS;col++){
			if(board[row][col] == symbol && board[row+1][col] == symbol && board[row+2][col]==symbol &&  board[row+3][col]==symbol){
				return true;
			}
		}
	}
	for(row=0;row<ROWS-3;row++){
		for(col=0;col<COLS-3;col++){
			if(board[row][col] == symbol && board[row+1][col+1] == symbol && board[row+2][col+2]==symbol &&  board[row+3][col+3]==symbol){
				return true;
			}
		}
	}
	for(row=0;row<ROWS;row++){
		for(col=0;col<COLS-3;col++){
			if(board[row][col] == symbol && board[row-1][col+1] == symbol && board[row-2][col+2]==symbol &&  board[row-3][col+3]==symbol){
				return true;
			}
		}
	}
	return false;
}
void printBoard(){
	int row,col;
	printf("\n");
	for(row=0;row<ROWS;row++){
		printf("|");
		for(col=0;col<COLS;col++){
			printf("%c|",board[row][col]);
		}
		printf("\n");
	}
	printf(" 1 2 3 4 5 6 7");
	printf("\n");
}
int main(){
	srand(time(0));
	char currentPlayer;
	int col;
	int mode;
	printf("\n*****Choose the game mode******\n");
	printf("\n1.Two Players\n2.One Player");
	printf("\nEnter choice:");
	scanf("%d",&mode);
	if(mode == 1){
		printf("#### Two Players ####");
		currentPlayer = 'X';
		initializeBoard();
		while(true){
			printBoard();
			printf("Player %c's turn.Enter a column number(1-7);",currentPlayer);
			scanf("%d",&col);
			col--;
			if(isValidMove(col)){
				makeMove(col,currentPlayer);
				if(checkWin(currentPlayer)){
					printBoard();
					printf("\n");
					printf("Player %c WINS!!!",currentPlayer);
					printf("\n");
					break;
				}
				else if(isBoardFull()){
				
					printBoard();
					printf("\n");
					printf("It's a DRAW!!!");
					printf("\n");
					break;
				}
				if(currentPlayer == 'X'){
					currentPlayer = 'O';
				}
				else{
					currentPlayer = 'X';
				}
			}
			else{
				printf("\n");
				printf("Invalid move.Try again.");
				printf("\n");
			}
		}
	}
	else{
		printf("#### One Player ####");
		currentPlayer = 'X';
		initializeBoard();
		while(true){
			printBoard();
			printf("Player %c's turn.Enter a column number(1-7);",currentPlayer);
			if(currentPlayer == 'O'){
				col=1+rand()%7;
				printf("%d",col);
				col--;
			}
			else{
				scanf("%d",&col);
				col--;
			}
			if(isValidMove(col)){
				makeMove(col,currentPlayer);
				if(checkWin(currentPlayer)){
				
					printBoard();
					printf("\n");
					printf("Player %c WINS!!!",currentPlayer);
					printf("\n");
					break;
				}
				else if(isBoardFull()){
				
					printBoard();
					printf("\n");
					printf("It's a DRAW!!!");
					printf("\n");
					break;
				}
				if(currentPlayer == 'X'){
					currentPlayer = 'O';
				}
				else{
					currentPlayer = 'X';
				}
			}	
			else{
				printf("\n");
				printf("Invalid move.Try again.");
				printf("\n");
			}
		}	
	}

	return 0;
}