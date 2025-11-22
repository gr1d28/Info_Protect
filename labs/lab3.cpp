#include "labs.hpp"

int main()
{
    srand(time(NULL));
    long long ans = Hellman(59, 40, 19, 56);
    std::cout << "Answer: " << ans << "\n";
    return 0;
}