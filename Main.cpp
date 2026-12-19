#include "GameSession.h"

int main() {

    while (true) {
        int choice = showMainMenu();

        if (choice == 1) {
            startNewGame();
        }
        else if (choice == 2) {
            return 0;
        }
    }
}
