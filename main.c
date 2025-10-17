#include <stdio.h>
#include "bitstuff.h"
#include "game.h"


void testInit(GameState *state) {
	// For Testing Purposes, never used in actual code
	state->bpieces = 0;
	state->rpieces = 0;
	state->kings = 0;
	state->turn = 0;
	SetBit(&state->bpieces, 2*8 + 3);
	SetBit(&state->rpieces, 3*8+4);
	SetBit(&state->rpieces, 5*8+6);
	SetBit(&state->rpieces, 8);
}
int main() {
	GameState state;
	InitializeGame(&state);

	printf("Bitboard Checkers\n");
	printf("Instructions:\n");
	printf("Enter the position of the piece you want to move followed by where you want to move it\n");
	printf("Enter movements in the following form: row1 column1 row2 column2");
	printf("For example, entering \"2 2 3 3\" would move a piece from\nRow 2 Column 2 to Row 3 Column 3\n");
	printf("Beginning game:\n");

	while (1) {
		PrintBoard(&state);

		// Get the position of a piece and where to move it
		int row1, col1, row2, col2;
		printf("Enter move (row1, col1, row2, col2): ");
		scanf("%d %d %d %d", &row1, &col1, &row2, &col2);
		int pos1 = row1 * 8 + col1;
		int pos2 = row2 * 8 + col2;
		// Check to see if the move is valid
		if (IsValidMove(&state, pos1, pos2)) {
			MakeMove(&state, pos1, pos2);

			// Check the status of the game
			int status = IsGameOver(&state);
			if (status == 1) {
				printf("Red wins\n");
				break;
			}
			else if (status == 2) {
				printf("Black wins\n");
				break;
			}
		}
		else {
			printf("Invalid move. Try again\n");
		}
	}

    return 0;
}
