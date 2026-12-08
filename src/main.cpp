#include <cstdlib>
#include <ctime>
#include "GameApp.h"

// Author: Ayesha Ghazi

int main() {
    srand((unsigned int)time(nullptr));
    GameApp app;
    app.run();
    return 0;
}
