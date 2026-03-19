#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <iomanip>
using namespace std;

int main() {
    srand(time(0));

    int minutes;
    cout << "Enter number of minutes for each drunkard to stagger: ";
    cin >> minutes;

    const int SECONDS = minutes * 60;
    const int NUM_DRUNKARDS = 10000;

    //  Expected distance calculation 
    // 9 equally probable moves. Step distances:
    // stay (0,0):       distance = 0
    // cardinal (4):     distance = 1
    // diagonal (4):     distance = sqrt(2)
    // avg step length = (0 + 4*1 + 4*sqrt(2)) / 9
    double avgStep = (0.0 + 4.0 * 1.0 + 4.0 * sqrt(2.0)) / 9.0;
    double expectedDist = sqrt((double)SECONDS * avgStep);

    cout << fixed << setprecision(4);
    cout << "Expected distance: " << expectedDist << endl;

    //  Simulated average distance
    double totalDist = 0.0;

    for (int d = 0; d < NUM_DRUNKARDS; d++) {
        int x = 0, y = 0;

        for (int s = 0; s < SECONDS; s++) {
            int move = rand() % 9;
            int dx = 0, dy = 0;
            switch (move) {
            case 0: dx = 0; dy = 0; break;
            case 1: dx = 1; dy = 0; break;
            case 2: dx = -1; dy = 0; break;
            case 3: dx = 0; dy = 1; break;
            case 4: dx = 0; dy = -1; break;
            case 5: dx = 1; dy = 1; break;
            case 6: dx = 1; dy = -1; break;
            case 7: dx = -1; dy = 1; break;
            case 8: dx = -1; dy = -1; break;
            }
            x += dx;
            y += dy;
        }

        totalDist += sqrt((double)(x * x + y * y));
    }

    double avgDist = totalDist / NUM_DRUNKARDS;
    cout << "Average distance: " << avgDist << endl;

    return 0;
}