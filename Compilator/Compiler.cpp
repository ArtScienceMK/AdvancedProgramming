#include <stdlib.h>

int main() {
    system("g++ Scanner.cpp Lexer.cpp  MyError.cpp Reader.cpp Tree.cpp Lib.cpp -DDEBUG -DSTACK_DEBUG -std=c++20 -o front $(pkg-config --cflags --libs glib-2.0)");

    system("g++ Middlend.cpp Lib.cpp Reader.cpp Tree.cpp -o middle");
    
    system("g++ Backend.cpp MyError.cpp Tree.cpp Reader.cpp Lib.cpp -DDEBUG -DSTACK_DEBUG -std=c++20 -o back");

    system("g++ RevFrontend.cpp MyError.cpp Tree.cpp Reader.cpp Lib.cpp -DDEBUG -DSTACK_DEBUG -std=c++20 -o rfront");

    system("g++ Assembler.cpp MyError.cpp -DSTACK_DEBUG -o asm");

    system("g++ VirtualMachine.cpp MyError.cpp -DSTACK_DEBUG -o vm");

    return 0;
}