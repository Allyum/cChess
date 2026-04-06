#include "stdio.h"
#include "stdlib.h"
#include "moves.h"
#include "turn.h"

//check move direction for queen, also used for rook, jester and pawn
//direction is equal to: 0 for right, 1 for bottom right, 2 for bottom, 3 for bottom left, 4 for left , 5 for top left, 6 for top, 7 for top right, 8 for anything not legal
int checkDirection(int startPosx, int startPosy, int endPosx, int endPosy)
{
	if (startPosx < endPosx && startPosy == endPosy)//x+
	{
		return 0;
	}else if(startPosx < endPosx && startPosy > endPosy)//x+,y-
		{
			//(check if movement is 45°)
			if((endPosx - startPosx)  % (startPosy - endPosy) != 0)
			{
        		return 8;
			}else
			{
				return 1;
			}
	}else if (startPosx == endPosx && startPosy > endPosy)//y-
		{
			return 2;
		}
	else if (startPosx > endPosx && startPosy > endPosy)//x-,y-
    {
		if((startPosx - endPosx) % (startPosy - endPosy) != 0)
        	{
        		return 8;
        	}else
        	{
        		return 3;
        	}
    }else if (startPosx > endPosx && startPosy == endPosy)//x-
    {
    	return 4;
    }else if (startPosx > endPosx && startPosy < endPosy)//x-,y+
		{
    		if((startPosx - endPosx)  % (endPosy - startPosy) != 0)
    		{
    			return 8;
    		}else
			{
    			return 5;
    		}
    }else if (startPosx == endPosx && startPosy < endPosy)//y+
    {
      	return 6;
    }else if (startPosx < endPosx && startPosy < endPosy)//x+,y+
    {
    	if((endPosx - startPosx)  % (endPosy - startPosy) != 0)
    	{
    		return 8;
    	}else
        {
      		return 7;
        }
    }else
  	{
    	return 8;
    }
}

//return 1 if empty, 0 otherwise
int rookMove(Piece** board, Column startPosx, int startPosy, Column endPosx, int endPosy)
{
  	//check player team, return 1 if white, 2 if black
  	int color = isWhite(board [startPosx-1] [startPosy-1]);
	int count = 1;
    int direction = checkDirection(startPosx, startPosy, endPosx, endPosy);
	do
	{
		if (abs(startPosx - endPosx) == 0 || abs(startPosy - endPosy) == 0) {
			break;
		}else
		{
		switch (direction)
		{
			case 0:
				if(board [startPosx + count -1] [startPosy-1] != 0) //0 is EMPTY
				{
					printf("illegal move, another piece is on the way\n");
            		return 0;
            	};
				break;
            case 2:
				if(board [startPosx-1 ] [startPosy - count -1] != 0) //0 is EMPTY
				{
					printf("illegal move, another piece is on the way\n");
            		return 0;
            	};
				break;
            case 4:
				if(board [startPosx - count -1] [startPosy-1]!= 0) //0 is EMPTY
				{
					printf("illegal move, another piece is on the way\n");
            		return 0;
            	};
				break;
            case 6:
				if(board [startPosx -1] [startPosy + count -1] != 0) //0 is EMPTY
				{
					printf("illegal move, another piece is on the way\n");
            		return 0;
            	};
				break;
			case 1:
			case 3:
			case 5:
			case 7:
			case 8:
				printf("illegal move, piece cannot move in this direction\n");
				return 0;
			default:;
		}
		}
        count++;
	}while(abs(startPosx - endPosx) -1 >= count || abs(startPosy - endPosy) -1>= count);

	//place the rook of the right color (replace taken piece if present and opponent's)
			if (color == 1)
    		{
				if (isWhite(board [endPosx-1] [endPosy-1]) == 1)
				{
					printf("%s\n","You can't eat your own pieces!");
					whitePlay(board);
				}else
				{
					//delete rook from original pos
					placePiece(board, startPosx, startPosy, EMPTY);
					//place rook
					placePiece(board, endPosx, endPosy, WHITE_ROOK);
				}
    		}else //if player is black
    		{
    			if (isWhite(board [endPosx-1] [endPosy-1]) == 2)
    			{
    				printf("%s\n","You can't eat your own pieces!");
    				//blackPlay(board);
    			}else
    			//delete rook from original pos
    			placePiece(board, startPosx, startPosy, EMPTY);
    			//place rook
    			placePiece(board, endPosx, endPosy, BLACK_ROOK);
    		}
	return 1;
}

//return 1 if empty, 0 otherwise
int bishopMove(Piece** board, Column startPosx, int startPosy, Column endPosx, int endPosy)
{
  	//check player team, return 1 if white, 2 if black
  	int color = isWhite(board [startPosx-1] [startPosy-1]);
	int count = 1;
    int direction = checkDirection(startPosx, startPosy, endPosx, endPosy);
	do
	{
		if (abs(startPosx - endPosx) == 1 && abs(startPosy - endPosy) == 1)
		{
			break;
		}else
		if (abs(startPosx - endPosx) != abs(startPosy - endPosy))
		{
			printf("illegal move, piece cannot move in this direction\n");
			return 0;
		}else
		{
		switch (direction)
		{
			case 1:
				if(board [startPosx + count -1] [startPosy - count -1] != 0) //0 is EMPTY
				{
					printf("illegal move, another piece is on the way\n");
            		return 0;
            	};
				break;
            case 3:
				if(board [startPosx - count -1 ] [startPosy - count -1] != 0) //0 is EMPTY
				{
					printf("illegal move, another piece is on the way\n");
            		return 0;
            	};
				break;
            case 5:
				if(board [startPosx - count -1] [startPosy + count -1] != 0) //0 is EMPTY
				{
					printf("illegal move, another piece is on the way\n");
            		return 0;
            	};
				break;
            case 7:
				if(board [startPosx + count -1] [startPosy + count -1] != 0) //0 is EMPTY
				{
					printf("illegal move, another piece is on the way\n");
            		return 0;
            	};
				break;
			case 0:
			case 2:
			case 4:
			case 6:
			case 8:
				printf("illegal move, piece cannot move in this direction\n");
				return 0;
			default:;
		}
		}
        count++;
	}while(abs(startPosx - endPosx) -1 >= count || abs(startPosy - endPosy) -1>= count);

	//place the jester of the right color (replace taken piece if present and opponent's)
			if (color == 1)
    		{
				if (isWhite(board [endPosx-1] [endPosy-1]) == 1)
				{
					printf("%s\n","You can't eat your own pieces!");
					whitePlay(board);
				}else
				{
					//delete jester from original pos
					placePiece(board, startPosx, startPosy, EMPTY);
					//place jester
					placePiece(board, endPosx, endPosy, WHITE_BISHOP);
				}
    		}else //if player is black
    		{
    			if (isWhite(board [endPosx-1] [endPosy-1]) == 2)
    			{
    				printf("%s\n","You can't eat your own pieces!");
    				//blackPlay(board);
    			}else
    			//delete jester from original pos
    			placePiece(board, startPosx, startPosy, EMPTY);
    			//place jester
    			placePiece(board, endPosx, endPosy, BLACK_BISHOP);
    		}
	return 1;
}

//return 1 if empty, 0 otherwise
int queenMove(Piece** board, Column startPosx, int startPosy, Column endPosx, int endPosy)
{
  	//check player team, return 1 if white, 2 if black
  	int color = isWhite(board [startPosx-1] [startPosy-1]);
	int count = 1;
    int direction = checkDirection(startPosx, startPosy, endPosx, endPosy);
	do
	{
		if (direction % 2 != 0 && abs(startPosx - endPosx) != abs(startPosy - endPosy))
		{
			printf("illegal move, piece cannot move in this direction\n");
			return 0;
		}else
		if (abs(startPosx - endPosx) != 1 || abs(startPosy - endPosy) != 1)
		{
			break;
		}else
		{
		switch (direction)
		{
			case 0:
				if(board [startPosx + count -1] [startPosy-1] != 0) //0 is EMPTY
				{
					printf("illegal move, another piece is on the way\n");
					return 0;
				};
				break;
			case 1:
				if(board [startPosx + count -1] [startPosy - count -1] != 0) //0 is EMPTY
				{
					printf("illegal move, another piece is on the way\n");
            		return 0;
            	};
				break;
			case 2:
				if(board [startPosx-1 ] [startPosy - count -1] != 0) //0 is EMPTY
				{
					printf("illegal move, another piece is on the way\n");
					return 0;
				};
				break;
            case 3:
            	printf("case3");
				if(board [startPosx - count -1 ] [startPosy - count -1] != 0) //0 is EMPTY
				{
					printf("illegal move, another piece is on the way\n");
            		return 0;
            	};
				break;
			case 4:
				if(board [startPosx - count -1] [startPosy-1]!= 0) //0 is EMPTY
				{
					printf("illegal move, another piece is on the way\n");
					return 0;
				};
				break;
            case 5:
				if(board [startPosx - count -1] [startPosy + count -1] != 0) //0 is EMPTY
				{
					printf("illegal move, another piece is on the way\n");
            		return 0;
            	};
				break;
			case 6:
				if(board [startPosx -1] [startPosy + count -1] != 0) //0 is EMPTY
				{
					printf("illegal move, another piece is on the way\n");
					return 0;
				};
				break;
            case 7:
				if(board [startPosx + count -1] [startPosy + count -1] != 0) //0 is EMPTY
				{
					printf("illegal move, another piece is on the way\n");
            		return 0;
            	};
				break;
			case 8:
				printf("illegal move, piece cannot move in this direction\n");
				return 0;
			default:;
		}
		}
        count++;
	}while(abs(startPosx - endPosx) -1 >= count || abs(startPosy - endPosy) -1>= count);

	//place the queen of the right color (replace taken piece if present and opponent's)
			if (color == 1)
    		{
				if (isWhite(board [endPosx-1] [endPosy-1]) == 1)
				{
					printf("%s\n","You can't eat your own pieces!");
					whitePlay(board);
				}else
				{
					//delete queen from original pos
					placePiece(board, startPosx, startPosy, EMPTY);
					//place queen
					placePiece(board, endPosx, endPosy, WHITE_QUEEN);
				}
    		}else //if player is black
    		{
    			if (isWhite(board [endPosx-1] [endPosy-1]) == 2)
    			{
    				printf("%s\n","You can't eat your own pieces!");
    				//blackPlay(board);
    			}else
    			//delete queen from original pos
    			placePiece(board, startPosx, startPosy, EMPTY);
    			//place queen
    			placePiece(board, endPosx, endPosy, BLACK_QUEEN);
    		}
	return 1;
}

int knightMove(Piece** board, Column startPosx, int startPosy, Column endPosx, int endPosy)
{
	int color = isWhite(board [startPosx-1] [startPosy-1]);
	//return 0 if any of the following is wrong : max move x+2 y+2 && x != y && x != 0 && y != 0, return 1 otherwise
	if (abs(startPosx - endPosx) >2 || abs(startPosy - endPosy) >2 || abs(startPosx - endPosx) ==  abs(startPosy - endPosy) || abs(startPosx - endPosx) == 0 || abs(startPosy - endPosy) == 0)
	{
		printf("illegal move, piece cannot move in this direction \n");
		return 0;
	}
	else
	{
		//place the knight of the right color (replace taken piece if present and opponent's)
		if (color == 1)
		{
			if (isWhite(board [endPosx-1] [endPosy-1]) == 1)
			{
				printf("%s\n","You can't eat your own pieces!");
				whitePlay(board);
			}else
			{
				//delete knight from original pos
				placePiece(board, startPosx, startPosy, EMPTY);
				//place knight
				placePiece(board, endPosx, endPosy, WHITE_KNIGHT);
			}
		}else //if player is black
		{
			if (isWhite(board [endPosx-1] [endPosy-1]) == 2)
			{
				printf("%s\n","You can't eat your own pieces!");
				//blackPlay(board);
			}else
				//delete knight from original pos
					placePiece(board, startPosx, startPosy, EMPTY);
			//place knight
			placePiece(board, endPosx, endPosy, BLACK_KNIGHT);
		}
		return 1;
	}
}


//return 0 if movement is over one case form start pos, return 1 otherwise
int limitMovement(Piece** board, Column startPosx, int startPosy, Column endPosx, int endPosy)
{
	if (abs(startPosx - endPosx) >1 || abs(startPosy - endPosy) >1)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

int kingMove (Piece** board, Column startPosx, int startPosy, Column endPosx, int endPosy)
{
	int color = isWhite(board [startPosx-1] [startPosy-1]);
	if (limitMovement(board, startPosx, startPosy, endPosx, endPosy)) {
		printf("illegal move, piece cannot move this far\n");
		return 0;
	}
	else
	{
		//place the king of the right color (replace taken piece if present and opponent's)
		if (color == 1)
		{
			if (isWhite(board [endPosx-1] [endPosy-1]) == 1)
			{
				printf("%s\n","You can't eat your own pieces!");
				whitePlay(board);
			}else
			{
				//delete king from original pos
				placePiece(board, startPosx, startPosy, EMPTY);
				//place king
				placePiece(board, endPosx, endPosy, WHITE_KING);
			}
		}else //if player is black
		{
			if (isWhite(board [endPosx-1] [endPosy-1]) == 2)
			{
				printf("%s\n","You can't eat your own pieces!");
				//blackPlay(board);
			}else
				//delete king from original pos
					placePiece(board, startPosx, startPosy, EMPTY);
			//place king
			placePiece(board, endPosx, endPosy, BLACK_KING);
		}
		return 1;
	}
}


//for pawn eating check if there is an opponent pawn in board [starPosy +1] [starPosx +/-1], if yes allow
int pawnMove(Piece** board, Column startPosx, int startPosy, Column endPosx, int endPosy)
{
	int color = isWhite(board [startPosx-1] [startPosy-1]);
	int direction = checkDirection(startPosx, startPosy, endPosx, endPosy);
	//for double step on start
	if (startPosy == 2 && color == 1 && endPosy == 4)
		{
				placePiece(board, startPosx, startPosy, EMPTY);
				placePiece(board, endPosx, endPosy, WHITE_PAWN);
		}else if (startPosy == 7 && color == 2 && endPosy == 5)
		{
			placePiece(board, startPosx, startPosy, EMPTY);
			placePiece(board, endPosx, endPosy, WHITE_PAWN);
		}else if (limitMovement(board, startPosx, startPosy, endPosx, endPosy) )
		{
			printf("illegal move, piece cannot move this far\n");
			return 0;
		}
	//for eating in diags
	if (board [endPosx] [endPosy] != EMPTY && endPosy - startPosy == 1 && startPosx != endPosx && color != isWhite(board [endPosx-1] [endPosy-1]))
	{
		if (color == 1)
		{
			placePiece(board, startPosx, startPosy, EMPTY);
			placePiece(board, endPosx, endPosy, WHITE_PAWN);
		}
		else
		{
			placePiece(board, startPosx, startPosy, EMPTY);
			placePiece(board, endPosx, endPosy, BLACK_PAWN);
		}
		return 1;
	}else if (color == 1 && direction != 6 || color == 2 && direction != 2)
	{
		printf("illegal move, either piece cannot move in this direction or one of your pieces is already here\n");
		return 0;
	}else
	{
		if (color == 1)
		{
			placePiece(board, startPosx, startPosy, EMPTY);
			placePiece(board, endPosx, endPosy, WHITE_PAWN);
		}
		else
		{
			placePiece(board, startPosx, startPosy, EMPTY);
			placePiece(board, endPosx, endPosy, BLACK_PAWN);
		}
		return 1;
	}
}


