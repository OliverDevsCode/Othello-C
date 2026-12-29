#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <stdbool.h>
#include <sys/wait.h>




void mode_selection(){
	printf("Select a mode:\n");
	printf("1. Player vs Player\n");
	printf("2. Player vs Computer\n");
	printf("3. Computer vs Computer\n");
	printf("4. Computer vs Computer Simulation 1000\n");
}

void safe_input(char *buff, size_t size){
	char* scan = fgets(buff,size,stdin);
	while(scan == NULL){
		printf("invalid please try again: \n");
		scan = fgets(buff,size,stdin);
	}
}


int check(int player, int board[], int index){
	if(board[index] != 0) return 0;
	int opponent = 3 - player;
	int col = index % 8;
	int row = index / 8;

	int flipped = 0;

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
		n_col = col;
		n_row = row;
		for(int j =0; j < moves; j++){
			int n_index = ((n_row) * 8 ) + (n_col);
			n_col += vecs[i][0];
			n_row += vecs[i][1];
			if(board[n_index] != player){
				flipped ++;
			}
			board[n_index] = player;
		}
	}
	return flipped;
}

int getPossibleMoves(int player, int board[],int move_board[]){

	for(int i =0; i < 64; i++){
		move_board[i] = 0;
	}

	int tmpboard[64];
	int possible = 0;

	
	for(int i =0; i < 64; i++){
		memcpy(tmpboard,board,sizeof(int)*64);
		int moves = check(player,tmpboard,i);
		if(moves > 0){
			move_board[i] = 1;
			possible ++;
		}
	}
	return possible;
}



int valid_pos(int player, int board[], int index){
	//check all directions
	// printf("index: %d \n",index);
	int flips = check(player,board,index);
	return flips;
}

int player_input(int turn, int board[], int *last){
	int player = (turn % 2) +1;
	printf("Player %d Enter input: \n",player);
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

	int flips = valid_pos(player,board,index);
	*last = index;
	return flips;
}



int get_computer_move_improved(int player, int board[],int *last){

	int tmpboard[64];
	int possible = 0;
	int possible_moves[64] = {0};
	
	for(int i =0; i < 64; i++){
		memcpy(tmpboard,board,sizeof(int)*64);
		int moves = check(player,tmpboard,i);
		if(moves > 0){
			possible_moves[possible] = i;
			possible ++;
		}
	}

	if(possible == 0){
		return 0;
	}

	int desired[64] = {
		100,-20,10,5,5,10,-20,100, 
		-20,-50,-2,-2,-2,-2,-50,-20, 
		10,-2,1,1,1,1,-2,10, 
		5,-2,1,0,0,1,-2,5, 
		5,-2,1,0,0,1,-2,5, 
		10,-2,1,1,1,1,-2,10, 
		-20,-50,-2,-2,-2,-2,-50,-20, 
		100,-20,10,5,5,10,-20,100};


	int index = 0;
	int largest = desired[possible_moves[0]];
	for(int i =0; i < possible; i++){
		int local_index = possible_moves[i];
		int weight = desired[local_index];
		// printf("weight: %d || largest: %d",weight,largest);
		if(weight > largest){
			index = i;
			largest = weight;
		}
	}

	int flips = check(player,board,possible_moves[index]);

	*last = possible_moves[index];

	// printf("last: %d \n",last);

	//printf("computer flipped %d | at index: %d \n",flips,possible_moves[index]);

	return flips;
}

int get_computer_move(int player, int board[],int *last){

	int tmpboard[64];
	int possible = 0;
	int possible_moves[64] = {0};
	
	for(int i =0; i < 64; i++){
		memcpy(tmpboard,board,sizeof(int)*64);
		int moves = check(player,tmpboard,i);
		if(moves > 0){
			possible_moves[possible] = i;
			possible ++;
		}
	}

	if(possible == 0){
		return 0;
	}

	int min = 0;
  	int max = possible -1;
  	int index = rand() % (max - min + 1) + min;

	int flips = check(player,board,possible_moves[index]);

	*last = possible_moves[index];

	// printf("last: %d \n",last);

	//printf("computer flipped %d | at index: %d \n",flips,possible_moves[index]);


	return flips;
}

int minimax(int player,int board[],int *last){
	const int depth = 10;

	int tmpboard[64];
	int possible = 0;
	int possible_moves[64] = {0};
	
	for(int i =0; i < 64; i++){
		memcpy(tmpboard,board,sizeof(int)*64);
		int moves = check(player,tmpboard,i);
		if(moves > 0){
			possible_moves[possible] = i;
			possible ++;
		}
	}

	if(possible == 0){
		return 0;
	}

	//for each possible move check

	int best_flips = -1000;
	int best_move = possible_moves[0];

	for(int i =0; i < possible; i++ ){
		//play "depth" rounds;
		int depthboard[64];
		int last = 0;
		memcpy(depthboard,board,sizeof(int)*64);
		int score[2] = {0,0};
		int flips = 0;
		flips = check(player,depthboard,possible_moves[i]);
		score[player-1] += flips;
		score[2-player] -= flips-1;
		for(int j=0; j <depth*2;j++){
			int p = (player + j) % 2 + 1;
			int flips = get_computer_move_improved(p,depthboard,&last);
			if(flips == 0){
				continue;
			}
			score[p-1] += flips;
			score[2-p] -= flips-1;
		}
		int delta = score[player-1] - score[2-player];
		if(delta > best_flips){
			best_move = possible_moves[i];
			best_flips = delta;
		}
	}

	int flips = check(player,board,best_move);
	*last = best_move;
	return flips;

}

void draw_board(int board[],int move_board[],int score[],int *last){
	char alpha[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

	printf("\033[2J\033[H");
	//fflush(stdout);

	printf("Player 1: %d || Player 2: %d \n",score[0],score[1]);

	printf("  0    1    2    3    4    5    6    7 \n");
	for(int y =0; y < 8; y++){
		for(int x =0; x < 8;x++){
			int index = (y*8) + x;
			int piece = board[index];
			int possible = move_board[index];

			const char *bg = (index == *last) ? "\033[43m" : "";


			if(x == 0){
				printf("%c ",alpha[y]);
			}

			if(piece == 1){
				printf("%s\033[97m● \033[0m", bg);   // white
			}else if(piece == 2){
				printf("%s\033[32m● \033[0m", bg);  
			}else if(possible == 1){
				printf("\033[90m○ \033[0m");         // grey
			}else{
				printf("  ");                        // empty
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
	int score[2] = {2,2};
	int turn = 0;
	bool over = false;
	int passes = 0;
	int last = 0;
	while(!over){

		int player = (turn % 2)+1;
		int possible = getPossibleMoves(player,board,move_board);
		printf("possible moves: %d",possible);
		if(possible == 0){
			passes ++;
			if(passes > 1){
				break;
			}
			turn ++;
			continue;
		}else{
			passes = 0;
		}
		draw_board(board,move_board,score,&last);
		int flips = player_input(turn,board,&last);
		while(flips == 0){
			printf("invalid please try again: \n");
			flips = player_input(turn,board,&last);
		}

		int opponent = 1-(turn%2);
		score[turn%2] += flips;
		score[opponent] -= flips -1;
		// sleep(1);
		turn ++;
	}

	draw_board(board,move_board,score,&last);
	printf("GAME OVER \n");
	if(score[0] > score[1]){
		printf("Player 1 Won! \n");
	}
	else if(score[0] < score[1]){
		printf("Player 2 Won! \n");
	}else{
		printf("Draw! \n");
	}
}

void pvc_mode(int board[],int move_board[]){
	//● = player 1 = 1 on board
	//○ = player 2 = 2 on board
	int score[2] = {2,2};
	int turn = 0;
	bool over = false;
	int passes = 0;
	int last = 0;
	while(!over){

		int player = (turn % 2)+1;
		int possible = getPossibleMoves(player,board,move_board);
		printf("possible moves: %d",possible);
		if(possible == 0){
			passes ++;
			if(passes > 1){
				break;
			}
			printf("Player %d has no moves, passing\n", player);
			turn ++;
			continue;
		}else{
			passes = 0;
		}

		draw_board(board,move_board,score,&last);

		int flips = 0;

		if(turn % 2 == 0){
			//human
			flips = player_input(turn,board,&last);
			while(flips == 0){
				printf("invalid please try again: \n");
				flips = player_input(turn,board,&last);
			}
		}else{
			printf("Thinking.");
			fflush(stdout);
			sleep(1);
			fflush(stdout);
			printf(".");
			fflush(stdout);
			usleep(300000);
			fflush(stdout);
			printf(".");
			fflush(stdout);
			usleep(300000);
			printf(". \n");
			flips = minimax(player,board,&last);
		}


		int opponent = 1-(turn%2);
		score[turn%2] += flips;
		score[opponent] -= flips-1;
		// sleep(1);
		turn ++;
	}

	draw_board(board,move_board,score,&last);
	printf("GAME OVER \n");
	if(score[0] > score[1]){
		printf("Player 1 Won! \n");
	}
	else if(score[0] < score[1]){
		printf("Player 2 Won! \n");
	}else{
		printf("Draw! \n");
	}
}

void cvc_mode(int board[],int move_board[]){
	//● = player 1 = 1 on board
	//○ = player 2 = 2 on board
	int score[2] = {2,2};
	int turn = 0;
	bool over = false;
	int passes = 0;
	int last = 0;
	while(!over){

		int player = (turn % 2)+1;
		int possible = getPossibleMoves(player,board,move_board);
		printf("possible moves: %d \n",possible);
		if(possible == 0){
			passes ++;
			if(passes > 1){
				break;
			}
			printf("Player %d has no moves, passing\n", player);
			turn ++;
			continue;
		}else{
			passes = 0;
		}

		draw_board(board,move_board,score,&last);

		int flips = 0;

		printf("Thinking.");
		fflush(stdout);
		// sleep(1);
		fflush(stdout);
		printf(".");
		fflush(stdout);
		// usleep(300000);
		fflush(stdout);
		printf(".");
		fflush(stdout);
		usleep(300000);
		printf(". \n");

		if(turn % 2 == 0){
			// flips = get_computer_move(player,board,&last);
			flips = minimax(player,board,&last);
		}else{
			flips = get_computer_move_improved(player,board,&last);
		}

		int opponent = 1-(turn%2);
		score[turn%2] += flips;
		score[opponent] -= flips-1;
		// sleep(1);
		turn ++;
	}
	
	draw_board(board,move_board,score,&last);
	printf("GAME OVER [Turns: %d] \n",turn);
	if(score[0] > score[1]){
		printf("Player 1 Won! \n");
	}
	else if(score[0] < score[1]){
		printf("Player 2 Won! \n");
	}else{
		printf("Draw! \n");
	}
}

int cvc_sim(int board[],int move_board[],int minimax_player){
	//● = player 1 = 1 on board
	//○ = player 2 = 2 on board
	int score[2] = {2,2};
	int turn = 0;
	bool over = false;
	int passes = 0;
	int last = 0;
	while(!over){

		int player = (turn % 2)+1;
		int possible = getPossibleMoves(player,board,move_board);
		//printf("possible moves: %d \n",possible);
		if(possible == 0){
			passes ++;
			if(passes > 1){
				break;
			}
			//printf("Player %d has no moves, passing\n", player);
			turn ++;
			continue;
		}else{
			passes = 0;
		}

		// draw_board(board,move_board,score,&last);

		int flips = 0;

		if(turn < 6){
			flips = get_computer_move(player,board,&last);
		}else if(player == minimax_player){
			flips = minimax(player,board,&last);
		}else{
			flips = get_computer_move_improved(player,board,&last);
		}

		int opponent = 1-(turn%2);
		score[turn%2] += flips;
		score[opponent] -= flips-1;
		// sleep(1);
		turn ++;
	}
	
	//draw_board(board,move_board,score,&last);
	//printf("GAME OVER [Turns: %d] \n",turn);
	if(score[0] > score[1]){
		return 1;
	}
	else if(score[0] < score[1]){
		return 2;
	}else{
		return 0;
	}

}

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

	// int mode = 3;

	//commented out for speed testing
	int mode = -1;
	mode_selection();
	while(mode < 1 || mode > 4){
		scanf("%d",&mode);
		printf("\n invalid mode! Please try again: \n");
	}

	// printf("mode: %d \n",mode);

	srand(time(NULL));  

	if(mode == 1){
		pvp_mode(board,move_board);
	}
	if(mode == 2){
		pvc_mode(board,move_board);
	}
	if(mode == 3){
		cvc_mode(board,move_board);
	}
	if(mode == 4){
		//fixed amount for now
		const int sample = 5000;
		int results[3] = {0,0,0}; //draw | minimax | grid
		for(int i =0; i < sample;i++){
			int board[64] = {0};
			board[27] = 1;
			board[35] = 2;
			board[28] = 2;
			board[36] = 1;

			srand(1234 + i/2);              
			int minimax_player = i % 2 + 1; 
			int outcome = cvc_sim(board,move_board,minimax_player);

			if(outcome == 0){
				results[0] ++;
			}else if(outcome == minimax_player){
				results[1] ++;
			}else{
				results[2] ++;
			}

			if(i%1000 == 0){
				printf(".");
				fflush(stdout);
			}
		}
		printf("\n");
		printf("Minimax Wins: %d | Grid Wins: %d | Draws: %d \n",results[1],results[2],results[0]);
		printf("Minimax Wins Percent: %d%% | Grid Wins Percent: %d%% | Draws Percent: %d%% \n",results[1]*100/sample,results[2]*100/sample,results[0]*100/sample);
	}

	return 0;
}