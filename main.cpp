#include "game.h"
#include "flecs.h"

int main() {
    const auto game = Game();
    game.GameLoop();
    return 0;
}
