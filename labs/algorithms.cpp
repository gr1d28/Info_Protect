#include "labs.hpp"

//первая лабораторная
//y = a^x mod p
__int128_t fast_pow(__int128_t a, __int128_t x, __int128_t p)
{
    __int128_t y = 1;
    while(x > 0)
    {
        if(x & 1)
            y = (y * a) % p;
        a = (a * a) % p;
        x >>= 1;
    }
    return y;
}

long long myrand(long long min, long long max)
{
    return (min + rand()%(max-min+1));
}

//вероятность, что число n простое (1/(2^k)%)
bool ferma(long long n, int k)
{
    long long a;
    for(int i = 0; i < k; ++i)
    {
        a = myrand(1, n - 1);
        if(fast_pow(a, n - 1, n) != 1)
        {
            return false;
        }
    }
    return true;
}

void template_fun(long long *U, long long *V, long long *T)
{
    for(int i = 0; i < 3; ++i)
    {
        T[i] = U[i];
        U[i] = V[i];
    }
    for(int i = 0; i < 3; ++i)
        V[i] = T[i];
}

//поиск наибольшего общего делителя
long long gcd(long long a, long long b)
{
    long long U[3] = {0, 1, 0}, V[3] = {0, 0, 1}, T[3], q;

    U[0] = a;
    V[0] = b;

    if(U[0] < V[0])
        template_fun(U, V, T);
    
    while(V[0])
    {
        q = U[0] / V[0];
        T[0] = U[0] % V[0];
        T[1] = U[1] - q * V[1];
        T[2] = U[2] - q * V[2];

        for(int i = 0; i < 3; ++i)
        {
            U[i] = V[i];
            V[i] = T[i];
        }
    }
     /*std::cout << "gcd(" << a << ", " << b << ") = " << U[0] << "\nx = "\
      << U[1] << ", y = " << U[2] << "\n";*/
    return U[0];
}

//вторая лабораторная, a^x = y mod p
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

/*---
Третья лабораторная
---*/

//проверка безопасного просто числа p
bool is_safe_prime(long long p)
{
    if(!ferma(p, 100))
        return false;
    
    long long q = (p - 1) / 2;
    return ferma(q, 100);
}

//функция для проверки, что g - первообразный корень по модулю p
bool is_primitive_root(long long g, long long p)
{
    if(g <= 1 || g >= p)
        return false;
    
    std::stack<long long> factors;
    long long x = p - 1;

    //находим простые делители числа p - 1
    for(int i = 2; i * i <= x; ++i)
    {
        if(x % i == 0)
        {
            factors.push(i);
            while(x % i == 0)
                x /= i;
        }
    }
    if(x > 1)
        factors.push(x);
    
    //проверяем условия для каждого простого делителя
    while(!factors.empty())
    {
        const long long exponent = (p - 1) / factors.top();
        factors.pop();

        if(fast_pow(g, exponent, p) == 1)
            return false;
    }
    return true;
}

long long generate_public_key(long long g, long long X, long long p)
{
    return fast_pow(g, X, p);
}

long long generate_private_key(long long Y, long long X, long long p)
{
    return fast_pow(Y, X, p);
}

long long Hellman(long long p, long long g, long long X_a, long long X_b)
{
    while((p <= 2) || (!is_safe_prime(p)))
    {
        std::cout << "The number P = " << p << ", is not prime\n";
        std::cout << "Enter new P = ";
        std::cin >> p;
    }

    while(!is_primitive_root(g, p))
    {
        std::cout << "The number g = " << g << ", is not primetive root of P == " << p << "\n";
        std::cout << "Enter new g = ";
        std::cin >> g;
    }

    while(X_a < 1 || X_a >= p)
    {
        std::cout << "The private key Xa must be less P == " << p << "\n";
        std::cout << "Enter new Xa = ";
        std::cin >> X_a;
    }
    
    while(X_a < 1 || X_a >= p)
    {
        std::cout << "The private key Xa must be less P == " << p << "\n";
        std::cout << "Enter new Xa = ";
        std::cin >> X_a;
    }

    while(X_b < 1 || X_b >= p)
    {
        std::cout << "The private key Xa must be less P == " << p << "\n";
        std::cout << "Enter new Xa = ";
        std::cin >> X_b;
    }

    long long Y_a, Y_b, Z_ab, Z_ba;

    Y_a = generate_public_key(g, X_a, p);
    Y_b = generate_public_key(g, X_b, p);

    std::cout << "Y_a = " << Y_a << "\n";
    std::cout << "Y_b = " << Y_b << "\n";

    Z_ab = generate_private_key(Y_b, X_a, p);
    Z_ba = generate_private_key(Y_a, X_b, p);

    std::cout << "Z_ab = " << Z_ab << "\n";
    std::cout << "Z_ba = " << Z_ba << "\n";

    if(Z_ab != Z_ba)
    {
        std::cerr << "Error in Hellman() function: mismatch of shared secret keys\n";
        return -1;
    }
    return Z_ab;
}

/*---
Четвертая лабораторная
---*/

//Возвращает такое d, что c * d mod m = 1   (взаимно простые c и d)
long long inversion(long long m, long long c)
{
    if(gcd(c, m) != 1)
    {
        std::cerr << "m == " << m << " is not coprime with c == " << c << "\n";
        return -1;
    }

    long long U[2] = {0, 0}, V[2] = {0, 1}, T[2], q, d;
    
    U[0] = m;
    V[0] = c;
    
    while(V[0])
    {
        q = U[0] / V[0];
        T[0] = U[0] % V[0];
        T[1] = U[1] - q * V[1];

        for(int i = 0; i < 2; ++i)
        {
            U[i] = V[i];
            V[i] = T[i];
        }
    }

    d = U[1] + m;

    //проверка
    if((c * d % m) != 1)
    {
        std::cerr << "Error in the inversion() function\n";
        return -1;
    }

    return d;
}

bool generate_Shamir_parameters(long long *p, long long *C_a, long long *C_b)
{
    bool gen_p, gen_C_a, gen_C_b;
    gen_p = gen_C_a = gen_C_b = false;
    int min_for_p = 256; //для char

    //input < p по условию
    *p = myrand(min_for_p + 1, 2000);
    for(int i = 0; i < 1000; ++i)
    {
        if(ferma(*p, 100))
        {
            gen_p = true;
            break;
        }
        *p = myrand(min_for_p + 1, 2000);
    }
    if(!gen_p)
    {
        std::cerr << "Error when generating p\n";
        return false;
    }

    *C_a = myrand(2, 1000);
    for(int i = 0; i < 100; ++i)
    {
        if(gcd(*C_a, *p - 1) == 1)
        {
            gen_C_a = true;
            break;
        }
        *C_a = myrand(2, 1000);
    }
    if(!gen_C_a)
    {
        std::cerr << "Error when generating Ca\n";
        return false;
    }

    *C_b = myrand(2, 1000);
    for(int i = 0; i < 100; ++i)
    {
        if(gcd(*C_b, *p - 1) == 1)
        {
            gen_C_b = true;
            break;
        }
        *C_b = myrand(2, 1000);
    }
    if(!gen_C_b)
    {
        std::cerr << "Error when generating Cb\n";
        return false;
    }
    return true;
}

bool generate_Shamir_D(long long const &p, long long const &C_a, long long const C_b, long long *D_a, long long *D_b)
{
    //поиск такого D, что C * D mod (p - 1) = 1
    *D_a = inversion(p - 1, C_a);
    *D_b = inversion(p - 1, C_b);

    if(*D_a == -1 || *D_b == -1)
    {
        if(*D_a == -1)
            std::cerr << "Error when generating Da\n";
        if(*D_b == -1)
            std::cerr << "Error when generating Db\n";
        return false;
    }
    return true;
}

bool check_Shamir_parameters(long long const &p, long long const &C_a, long long const &C_b)
{
    //проверка простоты p
    if(!ferma(p, 100))
    {
        std::cerr << "p == " << p <<" is a composite number\n";
        return false;
    }

    //проверка, что числа C взаимно просты с p - 1 (по условию)
    if(gcd(C_a, p - 1) != 1)
    {
        std::cerr << "Ca == " << C_a << " is not coprime with (p - 1) == " << p - 1 << "\n";
        return false;
    }
    if(gcd(C_b, p - 1) != 1)
    {
        std::cerr << "Cb == " << C_b << " is not coprime with (p - 1) == " << p - 1 << "\n";
        return false;
    }
    return true;
}

long long Shamir(long long p, long long C_a, long long C_b, long long D_a, long long D_b, long long input, bool encrypt)
{
    
    long long x1, x2;
    if(encrypt)
    {
        x1 = fast_pow(input, C_a, p);
        x2 = fast_pow(x1, C_b, p);
        return x2;
    }
    //decrypt
    x1 = fast_pow(input, D_a, p);
    x2 = fast_pow(x1, D_b, p);
    return x2;
}

/*---
Пятая лабораторная
---*/

bool generate_Elgamal_parameters(long long *p, long long *g, long long *x, int min, int max)
{
    bool gen_p, gen_g;
    gen_p = gen_g = false;
    // int min_for_p = 256; //для char

    //input < p по условию
    *p = myrand(min, max);
    for(int i = 0; i < 1000; ++i)
    {
        if(ferma(*p, 100))
        {
            gen_p = true;
            break;
        }
        *p = myrand(min, max);
    }
    if(!gen_p)
    {
        std::cerr << "Error when generating p\n";
        return false;
    }

    *g = myrand(2, *p - 2);
    for(int i = 0; i < 100; ++i)
    {
        if(is_primitive_root(*g, *p))
        {
            gen_g = true;
            break;
        }
        *g = myrand(2, *p - 2);
    }
    if(!gen_g)
    {
        std::cerr << "Error when generating g\n";
        return false;
    }

    *x = myrand(2, *p - 1);
    return true;
}

bool check_Elgamal_parameters(long long const &p, long long const &g, long long const &x)
{
    if(!ferma(p, 100))
    {
        std::cerr << "p == " << p <<" is a composite number\n";
        return false;
    }

    if(!is_primitive_root(g, p))
    {
        std::cerr << "g == " << g << " no primitive root\n";
        return false;
    }

    if(x <= 1 || x >= p)
    {
        std::cerr << "x == " << x << " does not meet the conditions (1 < x < p)\n";
        return false;
    }
    return true;
}

void Elgamal(long long p, long long g, long long x, u_int8_t *input, u_int16_t *a, u_int16_t *b, bool encrypt)
{
    if(encrypt)
    {
        long long k = myrand(2, p - 2);     //1 < k < p - 1
        long long y = fast_pow(g, x, p);    //открытй ключ

        *a = fast_pow(g, k, p);
        *b = (*input * fast_pow(y, k, p)) % p;
        return;
    }
    *input = (*b * fast_pow(*a, p - 1 - x, p)) % p;
}

/*---
Шестая лабораторная
---*/
bool generate_RSA_parameters(long long *N, long long *d, long long *c, int min, int max)
{
    long long P, Q, fi, gcd_res;
    bool gen_P, gen_Q;
    gen_P = gen_Q= false;
    // int min = 256; //для char

    P = myrand(min, max);
    for(int i = 0; i < 1000; ++i)
    {
        if(ferma(P, 100))
        {
            gen_P = true;
            break;
        }
        P = myrand(min, max);
    }
    if(!gen_P)
    {
        std::cerr << "Error when generating P\n";
        return false;
    }

    Q = myrand(min, max);
    for(int i = 0; i < 1000; ++i)
    {
        if(ferma(Q, 100))
        {
            if(P != Q)
            {
                gen_Q = true;
                break;
            }
        }
        Q = myrand(min, max);
    }
    if(!gen_Q)
    {
        std::cerr << "Error when generating Q\n";
        return false;
    }

    *N = P * Q;
    fi = (P - 1) * (Q - 1);

    for(int i = 0; i < 1000; i++)
    {
        *d = myrand(2, fi - 1);     //d < fi по условию
        gcd_res = gcd(*d, fi);
        if(gcd_res == 1)
            break;
    }
    if(gcd_res != 1)
    {
        std::cerr << "Error when generating d\n";
        return false;
    }

    *c = inversion(fi, *d);
    if(*c == -1)
        return false;
    return true;
}

long long RSA_alg(long long N, long long d, long long c, long long input, bool encrypt)
{
    if(encrypt)
    {
        return fast_pow(input, d, N);
    }
    return fast_pow(input, c, N);
}

/*---
Седьмая лабораторная
---*/
bool generate_Vernam_parameters(u_int64_t *p, u_int64_t *g, u_int64_t *X_a, u_int64_t *X_b)
{
    bool gen_p, gen_g;
    gen_p = gen_g = false;

    *p = myrand(0xFFFFFF, 0xFFFFFFFF);
    for(int i = 0; i < 1000000; ++i)
    {
        if(is_safe_prime(*p))
        {
            gen_p = true;
            break;
        }
        *p = myrand(0xFFFFFF, 0xFFFFFFFF);
    }
    if(!gen_p)
    {
        std::cerr << "Error when generating P\n";
        return false;
    }
    
    *g = myrand(0xFFFFFF, 0xFFFFFFFF);
    for(int i = 0; i < 1000; ++i)
    {
        if(is_primitive_root(*g, *p))
        {
            gen_g = true;
            break;
        }
        *g = myrand(0xFFFFFF, 0xFFFFFFFF);
    }
    if(!gen_g)
    {
        std::cerr << "Error when generating g\n";
        return false;
    }

    *X_a = myrand(1, *p - 1);
    *X_b = myrand(1, *p - 1);
    return true;
}


bool check_Vernam_parameters(u_int64_t &p, u_int64_t &g, u_int64_t &X_a, u_int64_t &X_b)
{
    if(!is_safe_prime(p))
    {
        std::cout << "The number P = " << p << ", is not prime\n";
        return false;
    }
    if(!is_primitive_root(g, p))
    {
        std::cout << "The number g = " << g << ", is not primetive root of P == " << p << "\n";
        return false;
    }
    if(X_a < 1 || X_a >= p)
    {
        std::cout << "The private key Xa must be less P == " << p << "\n";
        return false;
    }
    if(X_b < 1 || X_b >= p)
    {
        std::cout << "The private key Xa must be less P == " << p << "\n";
        return false;
    }
    return true;
}

u_int64_t Vernam(const u_int64_t &k, const u_int64_t &m) { return (k ^ m); }

/*---
Восьмая лабораторная
---*/
bool RSA_signature(FILE *doc, FILE *signature, long long N, long long d, long long c, size_t bit_depth, bool subscribe) //bit_depth - разрядность подписи
{                                                                                                                       //при bit_depth == 3, 1 байт -> 3 байта
    unsigned char digets[SHA256_DIGEST_LENGTH], e;
    unsigned int digets_len = SHA256_DIGEST_LENGTH;
    long long s;
    size_t buff_len = bit_depth / 8;
    if(bit_depth % 8 != 0)
        buff_len += 1;
    if(buff_len == 0)
    {
        std::cerr << "Error in bit_depth parameter\n";
        return false;
    }
    uint8_t buff8, buff[buff_len];

    EVP_MD_CTX* mdctx;
    mdctx = EVP_MD_CTX_new();
    if(mdctx == NULL)
    {
        std::cerr << "Error in EVP_MD_CTX_new()\n";
        return false;
    }
    if(EVP_DigestInit_ex(mdctx, EVP_sha256(), NULL) != 1)
    {
        std::cerr << "Error in EVP_DigestInit_ex()\n";
        return false;
    }

    while(fread(&buff8, sizeof(uint8_t), 1, doc) == 1)
    {
        if(EVP_DigestUpdate(mdctx, &buff8, 1) != 1)
        {
            std::cerr << "Error in EVP_DigestUpdate()\n";
            return false;
        }
    }
    if(EVP_DigestFinal_ex(mdctx, digets, &digets_len) != 1)
    {
        std::cerr << "Error in EVP_DigestFinal_ex()\n";
        return false;
    }

    if(subscribe)
    {
        for(unsigned int i = 0; i < digets_len; ++i)
        {
            s = fast_pow(digets[i], c, N);
            size_t shift = buff_len - 1;
            for(size_t j = 0; j < buff_len; ++j)
            {
                buff[j] = (s >> (shift * 8)) & 0xFF;
                --shift;
            }
            if(fwrite(buff, sizeof(uint8_t), buff_len, signature) != buff_len)
            {
                std::cerr << "Error writing to signature file\n";
                return false;
            }
        }
    }
    else
    {
        for(unsigned int i = 0; i < digets_len; ++i)
        {
            if(fread(buff, sizeof(uint8_t), buff_len, signature) != buff_len)
            {
                std::cerr << "Error reading signature file\n";
                return false;
            }
            size_t shift = buff_len - 1;
            s = 0;
            for(size_t j = 0; j < buff_len; ++j)
            {
                s += buff[j] << (shift * 8);
                --shift;
            }
            e = fast_pow(s, d, N);
            if(e != digets[i])
            {
                std::cerr << "The signature is incorrect\n";
                return false;
            }
        }
    }
    
    return true;
}

/*---
Девятая лабораторная
---*/
bool Elgamal_signature(FILE *doc, FILE *signature, long long p, long long g, long long x, size_t bit_depth, bool subscribe)
{
    unsigned char digets[SHA256_DIGEST_LENGTH];
    unsigned int digets_len = SHA256_DIGEST_LENGTH;
    long long u, s, r, k, k_inv, h, y;
    uint64_t res;
    bool gen_k = false;

    size_t buff_len = bit_depth / 8;
    if(bit_depth % 8 != 0)
        buff_len += 1;
    if(buff_len == 0)
    {
        std::cerr << "Error in bit_depth parameter\n";
        return false;
    }
    uint8_t buff8, buff[buff_len];

    EVP_MD_CTX* mdctx;
    mdctx = EVP_MD_CTX_new();
    if(mdctx == NULL)
    {
        std::cerr << "Error in EVP_MD_CTX_new()\n";
        return false;
    }
    if(EVP_DigestInit_ex(mdctx, EVP_sha256(), NULL) != 1)
    {
        std::cerr << "Error in EVP_DigestInit_ex()\n";
        return false;
    }

    while(fread(&buff8, sizeof(uint8_t), 1, doc) == 1)
    {
        if(EVP_DigestUpdate(mdctx, &buff8, 1) != 1)
        {
            std::cerr << "Error in EVP_DigestUpdate()\n";
            return false;
        }
    }
    if(EVP_DigestFinal_ex(mdctx, digets, &digets_len) != 1)
    {
        std::cerr << "Error in EVP_DigestFinal_ex()\n";
        return false;
    }

    if(subscribe)
    {
        k = myrand(2, p - 1);
        for(int i = 0; i < 1000; ++i)
        {
            if(gcd(k, p - 1) == 1)
            {
                gen_k = true;
                break;
            }
            k = myrand(2, p - 1);
        }
        if(!gen_k)
        {
            std::cerr << "Error when generating k\n";
            return false;
        }

        r = fast_pow(g, k, p);
        k_inv = inversion(p - 1, k);
        if(k_inv == -1)
            return false;

        size_t shift = sizeof(long long) - 1;
        for(unsigned int i = 0; i < sizeof(long long); ++i)
        {
            buff8 = (r >> (shift * 8)) & 0xFF;
            if(fwrite(&buff8, sizeof(uint8_t), 1, signature) != 1)
            {
                std::cerr << "Error writing \"r\" to signature file\n";
                return false;
            }
            --shift;
        }
        for(unsigned int i = 0; i < digets_len; ++i)
        {
            h = digets[i] + p - 1;                          //чтобы избежать отричцательных значений
            u = (h - (x * r) % (p - 1)) % (p - 1);
            s = (k_inv * u) % (p - 1);
            shift = buff_len - 1;
            for(size_t j = 0; j < buff_len; ++j)
            {
                buff[j] = (s >> (shift * 8)) & 0xFF;
                --shift;
            }
            if(fwrite(buff, sizeof(uint8_t), buff_len, signature) != buff_len)
            {
                std::cerr << "Error writing \"s\" to signature file\n";
                return false;
            }
        }
    }
    else
    {
        y = fast_pow(g, x, p);
        size_t shift = sizeof(long long) - 1;
        r = 0;
        for(unsigned int i = 0; i < sizeof(long long); ++i)
        {
            if(fread(&buff8, sizeof(uint8_t), 1, signature) != 1)
            {
                std::cerr << "Error reading \"r\" from signature file\n";
                return false;
            }
            r += buff8 << (shift * 8);
            --shift;
        }
        for(unsigned int i = 0; i < digets_len; ++i)
        {
            if(fread(&buff, sizeof(uint8_t), buff_len, signature) != buff_len)
            {
                std::cerr << "Error reading \"s\" from signature file\n";
                return false;
            }
            shift = buff_len - 1;
            s = 0;
            for(size_t j = 0; j < buff_len; ++j)
            {
                s += buff[j] << (shift * 8);
                --shift;
            }
            res = (fast_pow(y, r, p) * fast_pow(r, s, p)) % p;
            if(res != fast_pow(g, digets[i], p))
            {
                std::cerr << "The signature is incorrect\n";
                return false;
            }
        }
    }

    return true;
}

/*---
Десятая лабораторная
---*/
void generate_GOST_parameters(uint16_t *q, uint16_t *x, long long *a, long long *p)
{
    uint16_t b;
    long long g;
    *p = 4, *a = 1;
    //формируем два простых числа q и p. p = bq + 1
    do
    {
        *q = myrand(256, 65535);   //16 bit
        if(!ferma(*q, 100))
            continue;

        uint16_t b_max = (LLONG_MAX - 1) / (*q);    //чтобы не было переполнения p
        b = myrand(2, b_max);

        *p = (long long)b * (*q) + 1;
    } while(!ferma(*p, 100));

    do
    {
        g = myrand(2, (*p) - 1);
        *a = fast_pow(g, b, *p);
    } while(*a == 1);

    *x = myrand(1, (*q) - 1);   //секретный ключ
}

bool check_GOST_parameters(const uint16_t &q, const uint16_t &x, const long long &a, const long long &p)
{
    if(!ferma(p, 100))
    {
        std::cerr << "p == " << p <<" is a composite number\n";
        return false;
    }
    if(!ferma(q, 100))
    {
        std::cerr << "q == " << q <<" is a composite number\n";
        return false;
    }

    if(!(a > 1))
    {
        std::cerr << "a == " << a << " <= 1\n";
        return false;
    }

    if(x < 1 || x > q)
    {
        std::cerr << "Invalid secret key \"x\"\n";
        return false;
    }
    return true;
}

bool GOST_signature(FILE *doc, FILE *signature, uint16_t q, uint16_t x, long long a, long long p, bool subscribe)
{
    unsigned char digets[SHA256_DIGEST_LENGTH];
    unsigned int digets_len = SHA256_DIGEST_LENGTH;
    uint16_t k, r, s, v, u1, u2;
    uint64_t y, temp, h_inv;
    size_t buff_len = sizeof(uint16_t) * 2;
    uint8_t buff8, buff[buff_len];

    EVP_MD_CTX* mdctx;
    mdctx = EVP_MD_CTX_new();
    if(mdctx == NULL)
    {
        std::cerr << "Error in EVP_MD_CTX_new()\n";
        return false;
    }
    if(EVP_DigestInit_ex(mdctx, EVP_sha256(), NULL) != 1)
    {
        std::cerr << "Error in EVP_DigestInit_ex()\n";
        return false;
    }

    while(fread(&buff8, sizeof(uint8_t), 1, doc) == 1)
    {
        if(EVP_DigestUpdate(mdctx, &buff8, 1) != 1)
        {
            std::cerr << "Error in EVP_DigestUpdate()\n";
            return false;
        }
    }
    if(EVP_DigestFinal_ex(mdctx, digets, &digets_len) != 1)
    {
        std::cerr << "Error in EVP_DigestFinal_ex()\n";
        return false;
    }

    
    y = fast_pow(a, x, p);  //открытый ключ

    if(subscribe)
    {
        for(unsigned int i = 0; i < digets_len; ++i)
        {
            do
            {
                k = myrand(1, q - 1);
                while((r = (fast_pow(a, k, p) % q)) == 0)
                    k = myrand(1, q - 1);
                //s = (k * H(m) + x * r) % q
                temp = static_cast<uint32_t>(k * digets[i] + x * r);
                s = temp % q;
            } while(s == 0);
            size_t shift = sizeof(uint16_t) - 1;
            //заполнение buff двумя числами <r, s>
            for(unsigned int j = 0; j < sizeof(uint16_t); ++j)
            {
                buff[j] = (r >> (shift * 8)) & 0xFF;
                buff[j + sizeof(uint16_t)] = (s >> (shift * 8)) & 0xFF;
                --shift;
            }
            if(fwrite(buff, sizeof(uint8_t), buff_len, signature) != buff_len)
            {
                std::cerr << "Error writing to signature file\n";
                return false;
            }
        }
    }
    else
    {
        for(unsigned int i = 0; i < digets_len; ++i)
        {
            if(fread(buff, sizeof(uint8_t), buff_len, signature) != buff_len)
            {
                std::cerr << "Error reading from signature file\n";
                return false;
            }
            size_t shift = sizeof(uint16_t) - 1;
            r = 0;
            s = 0;
            for(unsigned int j = 0; j < sizeof(uint16_t); ++j)
            {
                r += buff[j] << (shift * 8);
                s += buff[j + sizeof(uint16_t)] << (shift * 8);
                --shift;
            }
            h_inv = inversion(q, digets[i]);
            temp = static_cast<uint64_t>(s * h_inv);
            u1 = temp % q;
            temp = static_cast<uint64_t>((q - r) * h_inv);
            u2 = temp % q;
            temp = static_cast<uint64_t>((fast_pow(a, u1, p) * fast_pow(y, u2, p)) % p);
            v = temp % q;
            if(v != r)
            {
                std::cerr << "The signature is incorrect\n";
                return false;
            }
        }
    }

    return true;
}

/*---
Одиннадцатая лабораторная
---*/

void generate_FIPS_parameters(uint16_t *q, uint16_t *x, long long *g, long long *p)
{
    long long h;
    *q = myrand(256, 65535);   //16 bit
    while(!ferma(*q, 100))
        *q = myrand(256, 65535);

    do
    {
        *p = myrand(256, 0x7fffffff);   //31bit
        while(!ferma(*p, 100))
            *p = myrand(256, 0x7fffffff);
    }while((((*p) - 1) % *q) != 0);

    h = 2;
    while(true)
    {
        *g = fast_pow(h, ((*p) - 1) / *q, *p);
        if(*g > 1)
            break;
        h += 1;
    }

    *x = myrand(1, (*q) - 1);   //секретный ключ
}

bool check_FIPS_parameters(const uint16_t &q, const uint16_t &x, const long long &g, const long long &p)
{
    if(!ferma(p, 100))
    {
        std::cerr << "p == " << p <<" is a composite number\n";
        return false;
    }
    if(!ferma(q, 100))
    {
        std::cerr << "q == " << q <<" is a composite number\n";
        return false;
    }

    if(!(g > 1))
    {
        std::cerr << "g == " << g << " <= 1\n";
        return false;
    }

    if(x < 1 || x > q)
    {
        std::cerr << "Invalid secret key \"x\"\n";
        return false;
    }

    return true;
}

bool FIPS_signature(FILE *doc, FILE *signature, uint16_t q, uint16_t x, long long g, long long p, bool subscribe)
{
    unsigned char digets[SHA256_DIGEST_LENGTH];
    unsigned int digets_len = SHA256_DIGEST_LENGTH;
    uint16_t k, r, s, v, u1, u2;
    uint64_t y, temp, s_inv, k_inv;
    size_t buff_len = sizeof(uint16_t) * 2;
    uint8_t buff8, buff[buff_len];

    EVP_MD_CTX* mdctx;
    mdctx = EVP_MD_CTX_new();
    if(mdctx == NULL)
    {
        std::cerr << "Error in EVP_MD_CTX_new()\n";
        return false;
    }
    if(EVP_DigestInit_ex(mdctx, EVP_sha256(), NULL) != 1)
    {
        std::cerr << "Error in EVP_DigestInit_ex()\n";
        return false;
    }

    while(fread(&buff8, sizeof(uint8_t), 1, doc) == 1)
    {
        if(EVP_DigestUpdate(mdctx, &buff8, 1) != 1)
        {
            std::cerr << "Error in EVP_DigestUpdate()\n";
            return false;
        }
    }
    if(EVP_DigestFinal_ex(mdctx, digets, &digets_len) != 1)
    {
        std::cerr << "Error in EVP_DigestFinal_ex()\n";
        return false;
    }

    
    y = fast_pow(g, x, p);  //открытый ключ

    if(subscribe)
    {
        for(unsigned int i = 0; i < digets_len; ++i)
        {
            do
            {
                k = myrand(1, q - 1);
                while((r = (fast_pow(g, k, p) % q)) == 0)
                    k = myrand(1, q - 1);
                k_inv = inversion(q, k);
                //s = (k^(-1) * (h + x*r)) mod q
                temp = static_cast<uint64_t>(digets[i] + x * r);
                temp *= k_inv;
                s = temp % q;
            } while(s == 0);
            size_t shift = sizeof(uint16_t) - 1;
            //заполнение buff двумя числами <r, s>
            for(unsigned int j = 0; j < sizeof(uint16_t); ++j)
            {
                buff[j] = (r >> (shift * 8)) & 0xFF;
                buff[j + sizeof(uint16_t)] = (s >> (shift * 8)) & 0xFF;
                --shift;
            }
            if(fwrite(buff, sizeof(uint8_t), buff_len, signature) != buff_len)
            {
                std::cerr << "Error writing to signature file\n";
                return false;
            }
        }
    }
    else
    {
        for(unsigned int i = 0; i < digets_len; ++i)
        {
            if(fread(buff, sizeof(uint8_t), buff_len, signature) != buff_len)
            {
                std::cerr << "Error reading from signature file\n";
                return false;
            }
            size_t shift = sizeof(uint16_t) - 1;
            r = 0;
            s = 0;
            for(unsigned int j = 0; j < sizeof(uint16_t); ++j)
            {
                r += buff[j] << (shift * 8);
                s += buff[j + sizeof(uint16_t)] << (shift * 8);
                --shift;
            }
            s_inv = inversion(q, s);
            temp = static_cast<uint64_t>(digets[i] * s_inv);
            u1 = temp % q;
            temp = static_cast<uint64_t>(r * s_inv);
            u2 = temp % q;
            temp = static_cast<uint64_t>((fast_pow(g, u1, p) * fast_pow(y, u2, p)) % p);
            v = temp % q;
            if(v != r)
            {
                std::cerr << "The signature is incorrect\n";
                return false;
            }
        }
    }

    return true;
}