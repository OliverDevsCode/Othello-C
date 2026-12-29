#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <sys/wait.h>




void mode_selection(){
	printf("Select a mode:\n");
	printf("1. Player vs Player\n");
	printf("2. Player vs Computer\n");
	printf("3. Computer vs Computer\n");
}

void safe_input(char *buff, size_t size){
	char* scan = fgets(buff,size,stdin);
	while(scan == NULL){
		printf("invalid please try again: \n");
		scan = fgets(buff,size,stdin);
	}
}


int check(int player, int board[], int index){
	int opponent = 3 - player;
	int col = index % 8;
	int row = index / 8;

	int possible = 0;

	int vecs[8][2] = {{1,0},{-1,0},{0,1},{0,-1},{-1,-1},{1,1},{-1,1},{1,-1}};
	for(int i =0; i < 8; i++){
		//check each direction
		int moves = 0;
		bool found = false;
		int n_col = col;
		int n_row = row;
		n_col += vecs[i][0];
		n_row += vecs[i][1];
		while(n_col < 8 && n_col >=0 && n_row >= 0 && n_row <8){
			//printf("[%d,%d] | row: %d | col: %d \n",vecs[i][0],vecs[i][1],n_row,n_col);
			moves ++;
			int n_index = ((n_row) * 8 ) + (n_col);
			int piece = board[n_index];
			// printf("piece: %d , player: %d",piece,player);
			if( piece == player){
				found = true;
				break;
			}
			if(piece != opponent){
				break;
			}
			n_col += vecs[i][0];
			n_row += vecs[i][1];
		}
		if(!found || moves < 2){
			// printf("no move found (moves: %d) \n",moves);
			continue;
		}
		//printf("VALID || FLIPPING... \n");
		possible ++;
		n_col = col;
		n_row = row;
		for(int j =0; j < moves; j++){
			int n_index = ((n_row) * 8 ) + (n_col);
			n_col += vecs[i][0];
			n_row += vecs[i][1];
			board[n_index] = player;
		}
	}
	return possible;
}

void getPossibleMoves(int player, int board[],int move_board[]){

	for(int i =0; i < 64; i++){
		move_board[i] = 0;
	}

	int tmpboard[64];

	
	for(int i =0; i < 64; i++){
		memcpy(tmpboard,board,sizeof(int)*64);
		int moves = check(player,tmpboard,i);
		if(moves > 0){
			move_board[i] = 1;
		}
	}
}



bool valid_pos(int player, int board[], int index){
	//check all directions
	// printf("index: %d \n",index);

	int possible = check(player,board,index);
	if(possible < 1){
		return false;
	}
	return true;
}

bool player_input(int turn, int board[]){
	printf("Player %d Enter input: \n",turn%2);
	char input[16];
	safe_input(input,sizeof(input));
	int col = (int) input[0];
	int row = (int) input[1];

	if( col < 48 || col > 55){
		//invalid row
		return false;
	}
	if(row < 65 || row > 72){
		return false;
	}


	//logic for checking if available

	int index = ((row-65) * 8 ) + (col-48);
	if(board[index] != 0){
		return false;
	}
	int player = turn % 2;
	bool valid = valid_pos(player+1,board,index);
	if(!valid){
		return false;
	}
	return true;
}

void draw_board(int player, int board[],int move_board[]){
	char alpha[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

	getPossibleMoves(player,board,move_board);

	printf("\033[2J\033[H");
	fflush(stdout);

	printf("  0    1    2    3    4    5    6    7 \n");
	for(int y =0; y < 8; y++){
		for(int x =0; x < 8;x++){
			int index = (y*8) + x;
			int piece = board[index];
			int possible = move_board[index];
			if(x == 0){
				printf("%c ",alpha[y]);
			}

			if(piece == 1){
				printf("\033[97m● \033[0m"); //white
			}else if(piece == 2){
				printf("\033[32m● \033[0m"); //black
			}else if(possible == 1){
    			printf("\033[90m○ \033[0m"); // grey
			}
			else{
				printf("  ");
			}
			if(x < 7){
				printf(" | ");
			}else{
				printf("\n");
			}
		}
	}
}


void pvp_mode(int board[],int move_board[]){
	//● = player 1 = 1 on board
	//○ = player 2 = 2 on board
	int turn = 0;
	bool over = false;
	while(!over){
		int player = (turn % 2)+1;
		draw_board(player,board,move_board);
		bool turn_status = player_input(turn,board);
		while(turn_status == false){
			printf("invalid please try again: \n");
			turn_status = player_input(turn,board);
		}
		// sleep(1);
		turn ++;
	}
};


int main(){
	printf(
    "      @ O @ O   WELCOME TO OLIVER'S   O @ O @\n"
    "\n"
    "   ___ _____ _   _ _____ _     _     ___\n"
    "  / _ \\_   _| | | | ____| |   | |   / _ \\\n"
    " | | | || | | |_| |  _| | |   | |  | | | |\n"
    " | |_| || | |  _  | |___| |___| |__| |_| |\n"
    "  \\___/ |_| |_| |_|_____|_____|_____\\___/\n"
    "\n"
    "      O @ O @ O @ O @ O @ O @ O @ O @ O @ O\n"
	);

	int board[64] = {0};
	int move_board[64] = {0};
	board[27] = 1;
	board[35] = 2;
	board[28] = 2;
	board[36] = 1;

	int mode = 1;

	// commented out for speed testing
	// int mode = -1;
	// mode_selection();
	// while(mode < 0 || mode > 3){
	// 	scanf("%d",&mode);
	// 	printf("\n invalid mode! Please try again: \n");
	// }

	// printf("mode: %d \n",mode);

	if(mode == 1){
		pvp_mode(board,move_board);
	}

	return 0;
};
