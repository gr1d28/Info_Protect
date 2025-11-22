#include <iostream>
#include <unordered_map>
#include <cmath>
#include <time.h>

long long myrand(long long min, long long max)
{
    return (min + rand()%(max-min+1));
}

long long fast_pow(long long a, long long x, long long p)
{
    long long y = (x & 1) ? a : 1;
    x >>= 1;
    while(x)
    {
        a = static_cast<long long>(std::pow(a, 2)) % p;
        if(x & 1)
            y *= a;
        x >>= 1;
    }
    y = y % p;
    return y;
}

//a^x = y mod p
long long baby_step_giant_step(long long a, long long y, long long p)
{
    long long m, k, temp, x = -1;

    if(a < 2)
    {
        std::cout << "a = ";
        std::cin >> a;
        if(a < 2)
        {
            a = myrand(2, 1000);
            std::cout << "a = " << a << "\n";
        }
    }
    if(p < 2)
    {
        std::cout << "p = ";
        std::cin >> p;
    }
    if(y < 2 || y >= p)
    {
        std::cout << "y = ";
        std::cin >> y;
        if(y == 0)
        {
            y = myrand(1, p - 1);
            std::cout << "y = " << y << "\n";
        }
    }

    k = m = static_cast<long long>(sqrt(p)) + 1;
    std::unordered_map<long long, long long> baby_map;


    temp = y % p; //первый шаг a^j * y где j == 0
    baby_map[temp] = 0;

    //шаг младенца
    for(int j = 1; j < m; ++j)
    {
        temp = (y * fast_pow(a, j, p)) % p;
        baby_map[temp] = j;
    }

    //шаг великана
    for(int i = 1; i <= k; ++i)
    {
        temp = fast_pow(a, i * m, p);
        if(baby_map.find(temp) != baby_map.end())
        {
            x = i * m - baby_map[temp]; //x = i * m - j
            break;
        }
    }
    return x;
}

int main()
{
    srand(time(NULL));
    long long res = baby_step_giant_step(22, 15, 17);    //2, 11, 13 answer = 7
    std::cout << "Result: " << res << "\n";
    return 0;
}