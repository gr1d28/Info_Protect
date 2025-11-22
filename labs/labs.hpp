#include <iostream>
#include <cmath>
#include <time.h>
#include <unordered_map>
#include <fstream>
#include <stack>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/sha.h>

long long myrand(long long min, long long max);

long long inversion(long long m, long long c);

__int128_t fast_pow(__int128_t a, __int128_t x, __int128_t p);

bool ferma(long long n, int k);

long long gcd(long long a, long long b);

long long baby_step_giant_step(long long a, long long y, long long p);

long long Hellman(long long p, long long g, long long X_a, long long X_b);

bool generate_Shamir_parameters(long long *p, long long *C_a, long long *C_b);

bool generate_Shamir_D(long long const &p, long long const &C_a, long long const C_b, long long *D_a, long long *D_b);

bool check_Shamir_parameters(long long const &p, long long const &C_a, long long const &C_b);

long long Shamir(long long p, long long C_a, long long C_b, long long D_a, long long D_b, long long input, bool encrypt);

bool generate_Elgamal_parameters(long long *p, long long *g, long long *x, int min, int max);

bool check_Elgamal_parameters(long long const &p, long long const &g, long long const &x);

void Elgamal(long long p, long long g, long long x, u_int8_t *input, u_int16_t *a, u_int16_t *b, bool encrypt);

bool generate_RSA_parameters(long long *N, long long *d, long long *c, int min, int max);

long long RSA_alg(long long N, long long d, long long c, long long input, bool encrypt);

bool generate_Vernam_parameters(u_int64_t *p, u_int64_t *g, u_int64_t *X_a, u_int64_t *X_b);

bool check_Vernam_parameters(u_int64_t &p, u_int64_t &g, u_int64_t &X_a, u_int64_t &X_b);

u_int64_t Vernam(const u_int64_t &k, const u_int64_t &m);

bool is_safe_prime(long long p);

bool RSA_signature(FILE *doc, FILE *signature, long long N, long long d, long long c, size_t bit_depth, bool subscribe);

bool Elgamal_signature(FILE *doc, FILE *signature, long long p, long long g, long long x, size_t bit_depth, bool subscribe);

void generate_GOST_parameters(uint16_t *q, uint16_t *x, long long *a, long long *p);

bool check_GOST_parameters(const uint16_t &q, const uint16_t &x, const long long &a, const long long &p);

bool GOST_signature(FILE *doc, FILE *signature, uint16_t q, uint16_t x, long long a, long long p, bool subscribe);

void generate_FIPS_parameters(uint16_t *q, uint16_t *x, long long *g, long long *p);

bool check_FIPS_parameters(const uint16_t &q, const uint16_t &x, const long long &g, const long long &p);

bool FIPS_signature(FILE *doc, FILE *signature, uint16_t q, uint16_t x, long long g, long long p, bool subscribe);