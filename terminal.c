#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include "conventions.h"
#include "map.h"
#include "regles.h"

int main() {
    // Initialize ncurses
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    start_color();

    // Check if terminal supports colors
    if (has_colors()) {
        init_pair(1, COLOR_BLUE, COLOR_BLACK);
        init_pair(2, COLOR_GREEN, COLOR_BLACK);
    }

    // Set up the display
    clear();
    attron(A_BOLD);
    mvprintw(0, 0, "Simple ncurses Terminal");
    attroff(A_BOLD);

    // Draw a box
    box(stdscr, 0, 0);

    // Display some text with color
    attron(COLOR_PAIR(1));
    mvprintw(2, 2, "Press any key to exit...");
    attroff(COLOR_PAIR(1));

    attron(COLOR_PAIR(2));
    mvprintw(4, 2, "Welcome to the terminal!");
    attroff(COLOR_PAIR(2));

    // Refresh the screen
    refresh();

    // Wait for user input
    getch();

    // End ncurses
    endwin();
    return 0;
}