#include "labs.hpp"

int main()
{
    srand(time(NULL));
    std::string filename_doc, filename_signature;
    FILE *doc, *signature;
    unsigned char mode;
    long long p, g, x;

    std::cout << "e - keyboard input\ng - parameter generation\n";
    std::cin >> mode;
    if(mode == 'g')
    {
        if(!generate_Elgamal_parameters(&p, &g, &x, 1000000000, 2000000000))    //10^9 <= p <= 2 * 10^9 по заданию
            return 0;
        std::cout << "p = " << p << "\n";
        std::cout << "g = " << g << "\n";
        std::cout << "x = " << x << "\n";
        
    }
    else if(mode == 'e')
    {
        std::cout << "p = ";
        std::cin >> p;
        std::cout << "g = ";
        std::cin >> g;
        std::cout << "x = ";
        std::cin >> x;
        if(!check_Elgamal_parameters(p, g, x))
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

        if(!Elgamal_signature(doc, signature, p, g, x, 31, true))   //10^9 <= p <= 2 * 10^9 по заданию - log2(2 * 10^9) = 31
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

        if(Elgamal_signature(doc, signature, p, g, x, 31, false))
            std::cout << "The signature is correct\n";

        fclose(doc);
        fclose(signature);
    }
    
    return 0;
}