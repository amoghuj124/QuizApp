#include "include\QuizApplication.h"
#include <iostream>

using namespace std;

int main() {
    try {
        // Initialize the data directory
        string dataDir = ".\\data";
        
        // Create and run the application
        QuizApplication app(dataDir);
        app.run();
    }
    catch (const exception& e) {
        cerr << "An error occurred: " << e.what() << endl;
        return 1;
    }

    return 0;
}
