#include "labs.hpp"
int main()
{
    srand(time(NULL));
    std::string filename_doc, filename_signature;
    FILE *doc, *signature;
    unsigned char mode;
    long long N, d, c;

    std::cout << "e - keyboard input\ng - parameter generation\n";
    std::cin >> mode;
    if(mode == 'g')
    {
        if(!generate_RSA_parameters(&N, &d, &c, 32500, 45000))
            return 0;
        std::cout << "N = " << N << "\n";
        std::cout << "d = " << d << "\n";
        std::cout << "c = " << c << "\n";
        
    }
    else if(mode == 'e')
    {
        std::cout << "N = ";
        std::cin >> N;
        std::cout << "d = ";
        std::cin >> d;
        std::cout << "c = ";
        std::cin >> c;
    }
    else
        return 0;

    std::cout << "e - subscribe\nc - check subscribe\n";
    std::cin >> mode;
    if(mode == 'e')
    {
        std::cout << "Enter document filename: ";
        std::cin >> filename_doc;
        std::cout << "Enter signature filename: ";
        std::cin >> filename_signature;

        doc = fopen(filename_doc.c_str(), "rb");
        signature = fopen(filename_signature.c_str(), "wb");

        if(!RSA_signature(doc, signature, N, d, c, 31, true)) //10^9 <= N <= 2 * 10^9 по заданию - log2(2 * 10^9) = 31
            std::cerr << "The file was not signed\n";

        fclose(doc);
        fclose(signature);
    }
    else if(mode == 'c')
    {
        std::cout << "Enter document filename: ";
        std::cin >> filename_doc;
        std::cout << "Enter signature filename: ";
        std::cin >> filename_signature;

        doc = fopen(filename_doc.c_str(), "rb");
        signature = fopen(filename_signature.c_str(), "rb");

        if(RSA_signature(doc, signature, N, d, c, 31, false))
            std::cout << "The signature is correct\n";

        fclose(doc);
        fclose(signature);
    }

    return 0;
}