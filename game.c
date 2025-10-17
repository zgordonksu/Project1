#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include "bitstuff.h"
#include "game.h"

/*
 * I do not know the most about checkers.
 * I Apoligize if there is inconsistencies with
 * the real way checkers is played.
*/
void InitializeGame(GameState *state) {
	// Zero out the variables
	state->bpieces = 0;
	state->rpieces = 0;
	state->kings = 0;
	// Zero means it is black's turn to move, One means its red's turn
	state->turn = 0;
	
	// Setup the black pieces
	for (int i = 0; i < 24; i++) {
	    if (i / 8 % 2 == 0 && i % 2 == 1) {
			SetBit(&state->bpieces, i);
		}
		else if (i / 8 % 2 == 1 && i % 2 == 0) {
		    SetBit(&state->bpieces, i);
		} 
	}
	
	// Setup the red pieces
	for (int i = 40; i < 64; i++) {
	    if (i / 8 % 2 == 0 && i % 2 == 1) {
			SetBit(&state->rpieces, i);
		}
		else if (i / 8 % 2 == 1 && i % 2 == 0) {
		    SetBit(&state->rpieces, i);
		}
	}
}

void PrintBoard(GameState *state) {
	// Black pieces are represented as b, red pieces are represented as r
	// If the piece is a king, the letter is uppercase
	// It is lowercase if it is not a king
	printf("  0 1 2 3 4 5 6 7\n");
	for (int i = 7; i >= 0; i--) {
		printf("%d ", i);
		for (int j = 0; j < 8; j++) {
			char piece = '.';
			int position = i * 8 + j;

			// Check to see if there is a red piece in this position
			if (GetBit(state->rpieces, position)) {
				// Check to see if the red piece is a king
				piece = GetBit(state->kings, position) ? 'R' : 'r';
			}
			// CHeck the black pieces
			else if (GetBit(state->bpieces, position)) {
				// Check if the piece is a king
				piece = GetBit(state->kings, position) ? 'B' : 'b';
			}

			printf("%c ", piece);
		}
		printf("\n");
	}

	printf("Current Turn: %s\n", (state->turn == 0) ? "Black" : "Red");
}

int IsValidMove(GameState *state, int from, int to) {
	// Checks to see if a move is legal or not
	// Check to see if to and from are out of bounds
	if (from < 0 || to < 0 || from >= 64 || to >= 64) {
		return 0;
	}

	// Make sure the spot a piece is moving to is empty
	if (GetBit(state->bpieces | state->rpieces, to)) {
		return 0;
	}

	// Make sure the player is moving their own piece and not the opponents piece
	int isBlack = GetBit(state->bpieces, from);
	int isRed = GetBit(state->rpieces, from);

	if (!isBlack && !isRed) {
		return 0;
	}
	if ((state->turn == 0 && !isBlack) || (state->turn == 1 && !isRed)) {
		return 0;
	}

	// Get the row and column of the to/from positions
	int fRow = from / 8;
	int fCol = from % 8;
	int tRow = to / 8;
	int tCol = to % 8;
	int rowDifference = tRow - fRow;
	int colDifference = tCol - fCol;

	// Check to see if the piece is moving over the same number of rows and columns (moving diagonally)
	if (abs(rowDifference) != abs(colDifference)) {
		return 0;
	}

	// Check to see if the piece is a king
	int isKing = GetBit(state->kings, from);

	// Check non-captures first
	if (abs(rowDifference) == 1) {
		if (!isKing) {
			// Don't allow backwards movement
			if (isBlack && rowDifference != 1) {
				return 0;
			}
			if (isRed && rowDifference != -1) {
				return 0;
			}
		}
		return 1;
	}
	// Check captures
	if (abs(rowDifference) == 2) {
		// Get information about the middle squares
		int midRow = (fRow + tRow) / 2;
		int midCol = (fCol + tCol) / 2;
		int midPosition = midRow * 8 + midCol;

		// There must be an opposite color piece on a middle square
		if (isBlack && !GetBit(state->rpieces, midPosition)) {
			return 0;
		}
		if (isRed && !GetBit(state->bpieces, midPosition)) {
			return 0;
		}

		if (!isKing) {
			// Don't allow backwards movement
			if (isBlack && rowDifference != 2) {
				return 0;
			}
			if (isRed && rowDifference != -2) {
				return 0;
			}
		}
		return 1;
	}

	// If the code makes it here, the move just isn't legal
	return 0;
}

int HasMoreJumps(GameState *state, int position) {
	// Checks to see if another jump is possible
	int row = position / 8;
	int column = position % 8;

	// Array to hold the directions for simplicity
	int directions[4][2] = {{2, 2}, {2, -2}, {-2, 2}, {-2, -2}};

	for (int i = 0; i < 4; i++) {
		int newRow = row + directions[i][0];
		int newColumn = column + directions[i][1];
		
		// Check to see if this position is out of bounds
		if (newRow < 0 || newRow >= 8 || newColumn < 0 || newColumn >= 8) {
			continue;
		}

		int newPosition = newRow * 8 + newColumn;
		
		// Check to see if it is a valid move
		if (IsValidMove(state, position, newPosition)) {
			return 1;
		}
	}

	// Nothing found
	return 0;
}

int MakeMove(GameState *state, int from, int to) {
	/*
	To make implementation easier in main.c, the method returns the following values:
	-1: Move was illegal
	0: Either no capture was made or a piece was captured, but there was no other legal jump and the turn is over
	1: A capture was made and there is another legal jump
	*/

	if (!IsValidMove(state, from, to)) {
		return -1;
	}
	
	// Move is legal
	// Create pointers that point to which pieces are yours and which pieces are the opponents
	// This just makes coding easier
	uint64_t *ownPieces = (state->turn == 0) ? &state->bpieces : &state->rpieces;
	uint64_t *opponentPieces = (state->turn == 0) ? &state->rpieces : &state->bpieces;
	
	// Move the pieces
	ClearBit(ownPieces, from);
	SetBit(ownPieces, to);

	if (GetBit(state->kings, from)) {
		// Move the king position
		ClearBit(&state->kings, from);
		SetBit(&state->kings, to);
	}

	// Deal with capturing
	int fRow = from / 8;
	int fColumn = from % 8;
	int tRow = to / 8;
	int tColumn = to % 8;
	int rowDifference = tRow - fRow;
	int colDifference = tColumn - fColumn;

	int captured = 0;
	if (abs(rowDifference) == 2 && abs(colDifference) == 2) {
		// A piece has been captured
		// Calculate the position of the captured piece
		int midRow = (fRow + tRow) / 2;
		int midColumn = (fColumn + tColumn) / 2;
		int midPosition = midRow * 8 + midColumn;
		ClearBit(opponentPieces, midPosition);
		// Should be fine if the bit is already 0
		ClearBit(&state->kings, midPosition);
		captured = 1;
	}

	// Check to see if a King Promotion is needed
	int row = to / 8;
	if (state->turn == 0 && row == 7) {
		SetBit(&state->kings, to);
	}
	if (state->turn == 1 && row == 0) {
		SetBit(&state->kings, to);
	}

	// Check to see if another jump is possible if a piece was captured
	if (captured && HasMoreJumps(state, to)) {
		return 1;
	}

	// Swap the turn
	state->turn ^= 1;
	return 0;
}

int HasLegalMoves(GameState *state, int player) {
	// Checks to see if a player can make any moves, used for checking wins
	int originalTurn = state->turn;
	state->turn = player;

	uint64_t pieces = (player == 0) ? state->bpieces : state->rpieces;
	for (int i = 0; i < 64; i++) {
		// Check to see if there is a bit here
		if (GetBit(pieces, i)) {
			// I was going to make this nicer, but I ran out of time
			// So this is just a brute force solution
			// There is definitely a faster way to do this
			for (int j = 0; j < 64; j++) {
				if (IsValidMove(state, i, j)) {
					state->turn = originalTurn;
					return 1;
				}
			}
		}
	}
	state->turn = originalTurn;
	return 0;
}

int IsGameOver(GameState *state) {
	/*
	Returns the following values:
	0: The game is not over
	1: Red won
	2: Black won
	*/
	// Check if either person has pieces left
	if (state->bpieces == 0) {
		return 1;
	}
	if (state->rpieces == 0) {
		return 2;
	}

	// Check for legal moves
	if (!HasLegalMoves(state, 0)) {
		return 2;
	}
	if (!HasLegalMoves(state, 1)) {
		return 1;
	}

	// Game is not over
	return 0;
}
