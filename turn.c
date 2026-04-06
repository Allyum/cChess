#include "stdio.h"
#include "turn.h"
#include <ctype.h>
#include "moves.h"
#include "board.h"

/*wincons :
check if your king can move
if not move is not legal
check if opponent king is in check (check every moves doable from king position and check if corresponding piece is there)
check if opponent king can move
if opponent king can't move and is in check player win
if opponent player can't move and
*/


//just for testing purposes
int iMissSomething = 1;

int player = 1; //player turn gestion

int isWhite(Piece piece)
{
	char ch = pieceToString(piece);
    if(ch >= 'a' && ch <= 'z')
    {
    	return 1;
    }
    else if (ch >= 'A' && ch <= 'Z')
    {
		return 2;
    }
    else return 3;
}
void whitePlay(Piece **board)
{
	displayBoard(board);
	printf("White player select a piece to play (ex:E2)\n");
	int startPosx = 0;
	int startPosy = 0;
	scanf(" %c %d", &startPosx , &startPosy);
	startPosx = toupper(startPosx) -64;
    if (isWhite(board [startPosx-1] [startPosy-1]) != 1)
	{
    	printf("Invalid piece (either opponent's or empty square, please select a valid piece)\n");
    	whitePlay(board);
	}
    else
    {
        printf("select a valid square to go to \n");
    	int endPosx = 0;
    	int endPosy = 0;
    	scanf(" %c %d", &endPosx, &endPosy);
    	endPosx = toupper(endPosx) -64;
  		switch (pieceToString(board [startPosx-1] [startPosy-1]))
    	{
        	case 'p':
  				if (pawnMove(board,startPosx,startPosy,endPosx,endPosy) == 0)
  				{
  					whitePlay(board);
  				}
  			break;
        	case 'b':
        		if (bishopMove(board,startPosx,startPosy,endPosx,endPosy) == 0)
        		{
        			whitePlay(board);
        		}
  			break;
        	case 'n':
  			if (knightMove(board,startPosx,startPosy,endPosx,endPosy) == 0)
  			{
  				whitePlay(board);
  			}
  			break;
        	case 'r':
        		if (rookMove(board,startPosx,startPosy,endPosx,endPosy) == 0)
        		{
        			whitePlay(board);
        		}
  			break;
	        case 'k':
  				if (kingMove(board,startPosx,startPosy,endPosx,endPosy) == 0)
  				{
  					whitePlay(board);
  				}
  			break;
        	case 'q':
        		if (queenMove(board,startPosx,startPosy,endPosx,endPosy) == 0)
        		{
        			whitePlay(board);
        		}
  			break;
  			default:;
    	}
	}
}


void blackPlay(Piece **board)
{
	displayBoard(board);
	printf("Black player select a piece to play (ex:E2)\n");
	int startPosx = 0;
	int startPosy = 0;
	scanf(" %c %d", &startPosx , &startPosy);
	startPosx = toupper(startPosx) -64;
	if (isWhite(board [startPosx-1] [startPosy-1]) != 2)
	{
		printf("Invalid piece (either opponent's or empty square, please select a valid piece)\n");
		blackPlay(board);
	}
	else
	{
		printf("select a valid square to go to \n");
		int endPosx = 0;
		int endPosy = 0;
		scanf(" %c %d", &endPosx, &endPosy);
		endPosx = toupper(endPosx) -64;
		switch (pieceToString(board [startPosx-1] [startPosy-1]))
		{
			case 'P':
				if (pawnMove(board,startPosx,startPosy,endPosx,endPosy) == 0)
				{
					blackPlay(board);
				}
			break;
			case 'B':
				if (bishopMove(board,startPosx,startPosy,endPosx,endPosy) == 0)
				{
					blackPlay(board);
				}
			break;
			case 'N':
				if (knightMove(board,startPosx,startPosy,endPosx,endPosy) == 0)
				{
					blackPlay(board);
				}
			break;
			case 'R':
				if (rookMove(board,startPosx,startPosy,endPosx,endPosy) == 0)
				{
					blackPlay(board);
				}
			break;
			case 'K':
				if (kingMove(board,startPosx,startPosy,endPosx,endPosy) == 0)
				{
					blackPlay(board);
				}
			break;
			case 'Q':
				if (queenMove(board,startPosx,startPosy,endPosx,endPosy) == 0)
				{
					blackPlay(board);
				}
			break;
			default:;
		}
	}
}


void turn(Piece** board)
{
	do
	{
 		if (player == 1)
  		{
			whitePlay(board);
    		player += 1;
  		}else if (player == 2)
  		{
  			blackPlay(board);
  			player -=1;
  		}else
  		{
    		printf("invalid player, enter 1 for white, 2 for black\n");
    		scanf("%d",&player);
  		}
	}while (iMissSomething == 1);//while (wincon != true);
}