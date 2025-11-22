#include "labs.hpp"

int main()
{
    srand(time(NULL));
    long long res = baby_step_giant_step(2, 11, 13);    //2, 11, 13 answer = 7
    std::cout << "Result: " << res << "\n";
    return 0;
}