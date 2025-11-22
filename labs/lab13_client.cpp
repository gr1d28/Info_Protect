#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <openssl/bn.h>
#include <openssl/rsa.h>
#include <uuid/uuid.h>
#include <random>
#include "lab13_macro.hpp"
#include "labs.hpp"

void vote(BIGNUM *n, BIGNUM *d, BIGNUM *ballot, BIGNUM *r, BN_CTX *ctx, uuid_t *id, bool yes, int server_socket);
void sendClientID(uuid_t *id, int server_socket);
void getPublicKeys(BIGNUM *n, BIGNUM *d, int server_socket);
void generateBallot(BIGNUM *ballot, bool yes);
void sendBlindMessage(BIGNUM *n, BIGNUM *d, BIGNUM *ballot, BIGNUM *r, BN_CTX *ctx, int server_socket);
void sendSignedBallot(BIGNUM *n, BIGNUM *ballot, BIGNUM *r, BN_CTX *ctx, int server_socket);

int main(int argc, char *argv[])
{
    int socketID;
    struct sockaddr_in servAddr;
    struct hostent *hp;
    int buf;
    BIGNUM *n, *d, *ballot, *r;
    BN_CTX *ctx;
    uuid_t id;
    bool yes = false;

    // Генерация uuid клиента
    uuid_generate(id);

    n = BN_new();
    d = BN_new();
    ballot = BN_new();
    r = BN_new();
    ctx = BN_CTX_new();

    if(argc < 4)
    {
        std::cout << "Пример ввода: ./client имя_хоста порт сообщение\n";
        exit(EXIT_FAILURE);
    }

    if((socketID = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        std::cerr << "Клиент не может открыть сокет для TCP\n";
        exit(EXIT_FAILURE);
    }

    bzero((char *)&servAddr, sizeof(servAddr));

    servAddr.sin_family = AF_INET;
    hp = gethostbyname(argv[1]);
    bcopy(hp->h_addr_list[0], &servAddr.sin_addr, hp->h_length);
    servAddr.sin_port = htons(atoi(argv[2]));

    if(connect(socketID, (struct sockaddr *)&servAddr, sizeof(servAddr)) < 0)
    {
        std::cerr << "Клиент не может соединиться\n";
        exit(EXIT_FAILURE);
    }

    std::cout << "Клиент готов к голосованию\n";

    buf = atoi(argv[3]);
    if(buf) yes = true;

    vote(n, d, ballot, r, ctx, &id, yes, socketID);

    shutdown(socketID, 2);
    BN_free(n);
    BN_free(d);
    BN_free(ballot);
    BN_free(r);
    BN_CTX_free(ctx);
    return 0;
}

void vote(BIGNUM *n, BIGNUM *d, BIGNUM *ballot, BIGNUM *r, BN_CTX *ctx, uuid_t *id, bool yes, int server_socket)
{
    sendClientID(id, server_socket);
    getPublicKeys(n, d, server_socket);
    generateBallot(ballot, yes);
    sendBlindMessage(n, d, ballot, r, ctx, server_socket);
    sendSignedBallot(n, ballot, r, ctx, server_socket);
}

void sendClientID(uuid_t *id, int server_socket)
{
    char *uuid_str = new char [37];
    uuid_unparse(*id, uuid_str);

    if(send(server_socket, uuid_str, 37, 0) < 0)
    {
        std::cerr << "Ошибка при отправке uuid клиента\n";
        exit(EXIT_FAILURE);
    }

    delete [] uuid_str;
}

void getPublicKeys(BIGNUM *n, BIGNUM *d, int server_socket)
{
    unsigned char *recvBuff = new unsigned char [N_LENGTH];

    bzero(recvBuff, N_LENGTH);

    if(recv(server_socket, recvBuff, N_LENGTH, 0) < 0)
    {
        std::cerr << "Ошибка при приёме N от сервера\n";
        exit(EXIT_FAILURE);
    }
    BN_bin2bn(recvBuff, N_LENGTH, n);

    bzero(recvBuff, N_LENGTH);

    if(recv(server_socket, recvBuff, N_LENGTH, 0) < 0)
    {
        std::cerr << "Ошибка при приёме D от сервера\n";
        exit(EXIT_FAILURE);
    }
    BN_bin2bn(recvBuff, N_LENGTH, d);
    BN_set_word(d, 65537); //временно

    delete [] recvBuff;
}

void generateBallot(BIGNUM *ballot, bool yes)
{
    unsigned char *num = new unsigned char [MESSAGE_LENGTH];

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 255);

    bzero(num, MESSAGE_LENGTH);

    for(int i = 0; i < MESSAGE_LENGTH; ++i)
        num[i] = static_cast<unsigned char>(dis(gen));

    if(yes)
        num[MESSAGE_LENGTH - 1] |= 1;
    else
        num[MESSAGE_LENGTH - 1] &= 0;

    BN_bin2bn(num, MESSAGE_LENGTH, ballot);
    delete [] num;
}

void sendBlindMessage(BIGNUM *n, BIGNUM *d, BIGNUM *ballot, BIGNUM *r, BN_CTX *ctx, int server_socket)
{
    BIGNUM *gcd_result, *r_d, *blined_m, *ballot_hash;
    unsigned char *sendBuff = new unsigned char [N_LENGTH];
    unsigned char *message = new unsigned char [MESSAGE_LENGTH];
    unsigned char *hash = new unsigned char [SHA256_DIGEST_LENGTH];
    gcd_result = BN_new();
    r_d = BN_new();
    blined_m = BN_new();
    ballot_hash = BN_new();

    bzero(sendBuff, N_LENGTH);

    // Генерация случайного blinding factor r, взаимно простого с n
    do {
        BN_rand(r, 2048, 0, 0);
        BN_mod(r, r, n, ctx);
        BN_gcd(gcd_result, r, n, ctx);
    } while(!BN_is_one(gcd_result));

    // Вычисление r^d mod n
    BN_mod_exp(r_d, r, d, n, ctx);

    // Вычисление хэша сообщения
    bzero(hash, SHA256_DIGEST_LENGTH);
    bzero(message, MESSAGE_LENGTH);
    BN_bn2bin(ballot, message);
    SHA256(message, MESSAGE_LENGTH, hash);
    BN_bin2bn(hash, SHA256_DIGEST_LENGTH, ballot_hash);

    // Вычисление blinded_message = ballot_hash * r^d mod n
    BN_mod_mul(blined_m, ballot_hash, r_d, n, ctx);

    // Отправка blined_message на сервер
    BN_bn2bin(blined_m, sendBuff);
    if(send(server_socket, sendBuff, N_LENGTH, 0) < 0)
    {
        std::cerr << "Ошибка при отправке h серверу\n";
        exit(EXIT_FAILURE);
    }

    BN_free(gcd_result);
    BN_free(r_d);
    BN_free(blined_m);
    BN_free(ballot_hash);
    delete [] sendBuff;
    delete [] message;
    delete [] hash;
}

void sendSignedBallot(BIGNUM *n, BIGNUM *ballot, BIGNUM *r, BN_CTX *ctx, int server_socket)
{
    BIGNUM *r_inv, *blined_signature, *signature;
    unsigned char *recvBuff = new unsigned char [N_LENGTH];
    unsigned char *sendBuffm = new unsigned char [MESSAGE_LENGTH];
    r_inv = BN_new();
    blined_signature = BN_new();
    signature = BN_new();

    bzero(recvBuff, N_LENGTH);

    // Получение слепой подписи от сервера
    if(recv(server_socket, recvBuff, N_LENGTH, 0) < 0)
    {
        std::cerr << "Ошибка при приёме blined_signature от сервера\n";
        exit(EXIT_FAILURE);
    }
    BN_bin2bn(recvBuff, N_LENGTH, blined_signature);

    // Вычисление r^(-1) mod n
    BN_mod_inverse(r_inv, r, n, ctx);

    // Вычисление signature = blinded_signature * r^(-1) mod n
    BN_mod_mul(signature, blined_signature, r_inv, n, ctx);

    bzero(sendBuffm, MESSAGE_LENGTH);

    BN_bn2bin(ballot, sendBuffm);
    if(send(server_socket, sendBuffm, MESSAGE_LENGTH, 0) < 0)
    {
        std::cerr << "Ошибка при отправке бюллетеня (m) на сервер\n";
        exit(EXIT_FAILURE);
    }

    bzero(recvBuff, N_LENGTH);

    BN_bn2bin(signature, recvBuff);
    if(send(server_socket, recvBuff, N_LENGTH, 0) < 0)
    {
        std::cerr << "Ошибка при отправке бюллетеня (s) на сервер\n";
        exit(EXIT_FAILURE);
    }


    BN_free(r_inv);
    BN_free(blined_signature);
    BN_free(signature);
    delete [] recvBuff;
    delete [] sendBuffm;
}