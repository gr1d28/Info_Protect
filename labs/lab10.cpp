#include "labs.hpp"

int main()
{
    srand(time(NULL));
    std::string filename_doc, filename_signature;
    FILE *doc, *signature;
    unsigned char mode;
    uint16_t q, x;
    long long p, a;

    std::cout << "e - keyboard input\ng - parameter generation\n";
    std::cin >> mode;
    if(mode == 'g')
    {
        generate_GOST_parameters(&q, &x, &a, &p);
        std::cout << "p = " << p << "\n";
        std::cout << "q = " << q << "\n";
        std::cout << "a = " << a << "\n";
        std::cout << "x = " << x << "\n";
    }
    else if(mode == 'e')
    {
        std::cout << "p = ";
        std::cin >> p;
        std::cout << "q = ";
        std::cin >> q;
        std::cout << "a = ";
        std::cin >> a;
        std::cout << "x = ";
        std::cin >> x;
        if(!check_GOST_parameters(q, x, a, p))
            return 0;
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

        if(!GOST_signature(doc, signature, q, x, a, p, true))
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

        if(GOST_signature(doc, signature, q, x, a, p, false))
            std::cout << "The signature is correct\n";

        fclose(doc);
        fclose(signature);
    }

    return 0;
}