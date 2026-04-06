cmake_minimum_required(VERSION 3.29)
project(untitled C)

set(CMAKE_C_STANDARD 11)

add_executable(untitled main.c
        main.c
        board.c
        board.h
        piece.c
        piece.h
        turn.c
        turn.h
        moves.c
        moves.h
)