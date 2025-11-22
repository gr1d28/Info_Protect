#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <unordered_set>
#include <signal.h>
#include <sys/wait.h>
#include <openssl/bn.h>
#include <openssl/rsa.h>
#include "lab13_macro.hpp"
#include "labs.hpp"

void generateServerKeys(BIGNUM *n, BIGNUM *c, BIGNUM *d, BN_CTX *ctx);
void signedFunc(BIGNUM *n, BIGNUM *c, BIGNUM *d, BN_CTX *ctx, int client_socket);
std::string recvClientID(int client_socket);
void sendPublicKeys(BIGNUM *n, BIGNUM *d, int client_socket);
void serverSign(BIGNUM *n, BIGNUM *c, BN_CTX *ctx, int client_socket);
bool checkSign(BIGNUM *n, BIGNUM *d, BN_CTX *ctx, int client_socket);
void reaper(int sig);

int main()
{
    int socketID = 0, SockClient = 0;
    unsigned int length;
    struct sockaddr_in servAddr, clientAddr;
    length = sizeof(servAddr);
    BIGNUM *n, *c, *d;
    BN_CTX *ctx;
    std::unordered_set<std::string> issued_ballots;
    std::string voter_id;

    n = BN_new();
    c = BN_new();
    d = BN_new();
    ctx = BN_CTX_new();

    generateServerKeys(n, c, d, ctx);


    if((socketID = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        std::cerr << "Сервер не может открыть сокет для TCP\n";
        exit(EXIT_FAILURE);
    }

    bzero((char *)&servAddr, length);

    servAddr.sin_family = AF_INET;
    servAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servAddr.sin_port = 0;

    if(bind(socketID, (struct sockaddr *)&servAddr, length))
    {
        fprintf(stderr, "Связывание сервера неудачно\n");
        exit(EXIT_FAILURE);
    }

    if(getsockname(socketID, (struct sockaddr *)&servAddr, &length))
    {
        std::cerr << "Ошибка при вызове getsockname()\n";
        exit(EXIT_FAILURE);
    }

    std::cout << "СЕРВЕР: номер порта - " << ntohs(servAddr.sin_port) << "\n";

    if(listen(socketID, 5) < 0)
    {
        std::cerr << "Ошибка при создании гнезда для установления соединения\n";
        exit(EXIT_FAILURE);
    }
    signal(SIGCHLD, reaper);
    while(1)
    {
        length = sizeof(clientAddr);

        if((SockClient = accept(socketID, (struct sockaddr *)&clientAddr, &length)) < 0)
        {
            std::cerr << "Неверный сокет для клиента\n";
            exit(EXIT_FAILURE);
        }

        //Проверка uuid клиента
        voter_id = recvClientID(SockClient);
        if(issued_ballots.find(voter_id) != issued_ballots.end())
        {
            std::cerr << "Пользователь " << voter_id << " уже получал бюллетень\n";
            close(SockClient);
            continue;
        }
        issued_ballots.insert(voter_id);
        std::cout << "Пользователю " << voter_id << " выдан бюллетень\n";

        switch(fork())
        {
            case(0):
                close(socketID);
                signedFunc(n, c, d, ctx, SockClient);
                close(SockClient);
                exit(EXIT_SUCCESS);
            default:
                close(SockClient);
                break;
            case(-1):
                std::cerr << "Ошибка при порождении дочернего процесса функцией fork()\n";
                exit(EXIT_FAILURE);
        }
    }
    shutdown(socketID, 2);
    return 0;
}

void reaper(int sig)
{
    int status;
    while(wait3(&status, WNOHANG, (struct rusage *) 0) >= 0);
}

void generateServerKeys(BIGNUM *n, BIGNUM *c, BIGNUM *d, BN_CTX *ctx)
{
    BIGNUM *p, *q, *p1, *q1, *phi;

    p = BN_new();
    q = BN_new();

    BN_generate_prime_ex(p, 1024, 1, NULL, NULL, NULL);
    BN_generate_prime_ex(q, 1024, 1, NULL, NULL, NULL);

    // Вычисление n = p * q (2048 бит)
    BN_mul(n, p, q, ctx);

    // Вычисление φ(n) = (p-1)*(q-1)
    p1 = BN_new();
    q1 = BN_new();
    phi = BN_new();

    BN_sub(p1, p, BN_value_one());
    BN_sub(q1, q, BN_value_one());
    BN_mul(phi, p1, q1, ctx);

    // Открытый ключ d = 65537
    BN_set_word(d, 65537);
    // Секретный ключ c = d^-1 mod phi
    BN_mod_inverse(c, d, phi, ctx);

    BN_free(p);
    BN_free(q);
    BN_free(p1);
    BN_free(q1);
    BN_free(phi);

    std::cout << "N = " << BN_bn2hex(n) << "\n";
    std::cout << "C = " << BN_bn2hex(c) << "\n";
    std::cout << "D = " << BN_bn2hex(d) << "\n";
}

std::string recvClientID(int client_socket)
{
    std::string res;
    char *recvBuff = new char [37];
    bzero(recvBuff, 37);
    if(recv(client_socket, recvBuff, 37, 0) < 0)
    {
        std::cerr << "Ошибка при приёме uuid клиента\n";
        exit(EXIT_FAILURE);
    }
    res = recvBuff;
    delete [] recvBuff;
    return res;
}

void sendPublicKeys(BIGNUM *n, BIGNUM *d, int client_socket)
{
    unsigned char *sendBuff = new unsigned char [N_LENGTH];

    bzero(sendBuff, N_LENGTH);

    // Преобразование BIGNUM в массив байт и отправка числа N
    BN_bn2bin(n, sendBuff);
    if(send(client_socket, sendBuff, N_LENGTH, 0) < 0)
    {
        std::cerr << "Ошибка при отправке сообщения числа N клиенту\n";
        exit(EXIT_FAILURE);
    }

    bzero(sendBuff, N_LENGTH);

    // Отправка числа D
    BN_bn2bin(d, sendBuff);
    if(send(client_socket, sendBuff, N_LENGTH, 0) < 0)
    {
        std::cerr << "Ошибка при отправке сообщения числа N клиенту\n";
        exit(EXIT_FAILURE);
    }

    delete [] sendBuff;
}

void serverSign(BIGNUM *n, BIGNUM *c, BN_CTX *ctx, int client_socket)
{
    BIGNUM *h, *s;
    h = BN_new();
    s = BN_new();
    unsigned char *recvBuff = new unsigned char[N_LENGTH];

    bzero(recvBuff, N_LENGTH);

    // Получение числа h от пользователя
    if(recv(client_socket, recvBuff, N_LENGTH, 0) < 0)
    {
        std::cerr << "Ошибка при получении h от клиента\n";
        exit(EXIT_FAILURE);
    }

    // Преобразование полученного числа в BIGNUM
    BN_bin2bn(recvBuff, N_LENGTH, h);

    // Подпись сервером
    BN_mod_exp(s, h, c, n, ctx);

    bzero(recvBuff, N_LENGTH);

    // Отправка подписи s клиенту
    BN_bn2bin(s, recvBuff);
    if(send(client_socket, recvBuff, N_LENGTH, 0) < 0)
    {
        std::cerr << "Ошибка при отправке s клиенту\n";
        exit(EXIT_FAILURE);
    }

    BN_free(h);
    BN_free(s);
    delete [] recvBuff;
}

bool checkSign(BIGNUM *n, BIGNUM *d, BN_CTX *ctx, int client_socket)
{
    unsigned char *recvBuffMessage = new unsigned char [MESSAGE_LENGTH];
    unsigned char *recvBuffSign = new unsigned char [N_LENGTH];
    unsigned char *hash = new unsigned char [SHA256_DIGEST_LENGTH];
    bool result = false, answer = false;
    BIGNUM *m, *s, *tmp;
    m = BN_new();
    s = BN_new();
    tmp = BN_new();

    bzero(recvBuffMessage, MESSAGE_LENGTH);
    bzero(recvBuffSign, N_LENGTH);
    bzero(hash, SHA256_DIGEST_LENGTH);

    if(recv(client_socket, recvBuffMessage, MESSAGE_LENGTH, 0) < 0)
    {
        std::cerr << "Ошибка при приёме сообщения m от клиента\n";
        exit(EXIT_FAILURE);
    }
    if(recv(client_socket, recvBuffSign, N_LENGTH, 0) < 0)
    {
        std::cerr << "Ошибка при приёме подписи s от клиента\n";
        exit(EXIT_FAILURE);
    }

    // Определение ответа (за, против)
    if(recvBuffMessage[MESSAGE_LENGTH - 1])
        answer = true;

    // Вычисление хеша сообщения
    SHA256(recvBuffMessage, MESSAGE_LENGTH, hash);
    // Конвертация в BIGNUM
    BN_bin2bn(hash, SHA256_DIGEST_LENGTH, m);
    BN_bin2bn(recvBuffSign, N_LENGTH, s);

    BN_mod_exp(tmp, s, d, n, ctx);

    result = (BN_cmp(m, tmp) == 0);
    if(result)
        std::cout << "Клиент ответил " << static_cast<uint16_t>(answer) << "\n";
    else
        std::cerr << "Ошибка при проверке подписи\nBN_cmp() = " << BN_cmp(m, tmp) << "\n";

    delete [] recvBuffMessage;
    delete [] recvBuffSign;
    delete [] hash;
    BN_free(m);
    BN_free(s);
    BN_free(tmp);

    return result;
}

void signedFunc(BIGNUM *n, BIGNUM *c, BIGNUM *d, BN_CTX *ctx, int client_socket)
{
    sendPublicKeys(n, d, client_socket);
    serverSign(n, c, ctx, client_socket);
    checkSign(n, d, ctx, client_socket);
}