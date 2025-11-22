#include <vector>
#include <random>
#include <algorithm>
#include <SFML/Graphics.hpp>
#include "labs.hpp"

#define NUMBER_TABLE_CARDS 5

class PokerGame
{
    private:
        std::size_t NumPlayers;
        std::vector<uint64_t> deck;
        std::unordered_map<uint64_t, std::string> MapCard;
        std::vector<std::pair<uint64_t, uint64_t>> PlayerKeys;    //(C_a, D_a), (C_b, D_b), ..., (C_n, D_n)
        u_int64_t P;
        bool errors;

        void initial_vector_deck(std::size_t number_of_cards)
        {
            for(std::size_t i = 2; i < number_of_cards + 2; ++i)
                deck.push_back(i);
        }

        void generate_safe_prime()
        {
            while(1)
            {
                P = myrand(2, 0xFFFFFFFFFFFF);
                if(is_safe_prime(P))
                    break;
            }
        }

        void generate_player_keys()
        {
            std::pair<uint64_t, uint64_t> keys;

            generate_safe_prime();
            // PlayerKeys.resize(NumPlayers);

            for(std::size_t i = 0; i < NumPlayers; ++i)
            {
                keys.first = myrand(2, P / 2);
                while(1)
                {
                    if(gcd(keys.first, P - 1) == 1)
                        break;
                    keys.first = myrand(2, P / 2);
                }

                keys.second = inversion(P - 1, keys.first);
                if(keys.second == UINT64_MAX)
                {
                    errors = true;
                    std::cerr << "Error when generating D parameter\n";
                    return;
                }

                PlayerKeys.push_back(keys);
            }
        }

        void initial_map_cards(std::size_t number_of_cards)
        {
            std::size_t index_suit = 0, index_rank, start_index_rank;
            std::size_t cards_per_suit = number_of_cards / 4, remainder = number_of_cards % 4;
            std::string suits[] = {"♥", "♦", "♣", "♠"};
            std::string ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

            start_index_rank = 13 - cards_per_suit;
            if(remainder)
            {
                index_suit = 4 - remainder;
                index_rank = start_index_rank - 1;
            }
            else
            {
                index_suit = 0;
                index_rank = start_index_rank;
            }

            for(std::size_t i = 2; i < number_of_cards + 2; ++i)
            {
                MapCard[i] = ranks[index_rank] + suits[index_suit];
                ++index_suit;
                if(index_suit == 4)
                {
                    index_suit = 0;
                    ++index_rank;
                }
            }
        }

    public:
        PokerGame(std::size_t number_of_players, std::size_t number_of_cards)
        {
            errors = false;
            if((number_of_players * 2 + 5) > number_of_cards)   //хватает ли карт на всех игроков
            {
                errors = true;
                std::cerr << "Карт слишком мало\n";
                return;
            }
            if(number_of_cards > 52)
            {
                errors = true;
                std::cerr << "Карт слишком много. Максимальное количество - 52\n";
                return;
            }

            NumPlayers = number_of_players;
            generate_player_keys();
            initial_vector_deck(number_of_cards);
            initial_map_cards(number_of_cards);
        }

        bool get_errors() { return errors; }

        void encrypt_deck()
        {
            if(errors)
                return;

            std::random_device rd;
            std::mt19937 g(rd());

            for(std::size_t i = 0; i < NumPlayers; ++i)
            {
                for(uint64_t &el : deck)
                    el = fast_pow(el, PlayerKeys[i].first, P);  //шифрование

                std::shuffle(deck.begin(), deck.end(), g);      //перемешивание
            }
        }

        std::pair<std::string, std::string> deal_cards(std::size_t player_index)
        {
            if(errors)
                return {"", ""};

            std::pair<uint64_t, uint64_t> playerCards = {0, 0};
            std::pair<std::string, std::string> playerCardsString = {"", ""};
            if(player_index >= NumPlayers)
            {
                std::cerr << "Player number " << player_index << " does not exist. Total players: " << NumPlayers << "\n";
                return playerCardsString;
            }

            //берем карты с верхушки колоды, так как они перемешаны всеми игроками
            playerCards.first = deck[player_index * 2];
            playerCards.second = deck[player_index * 2 + 1];

            //расшифровка карт путем передачи каждому игроку по очереди
            for(std::size_t j = 0; j < NumPlayers; ++j)
            {
                if(player_index == j) continue;

                playerCards.first = fast_pow(playerCards.first, PlayerKeys[j].second, P);
                playerCards.second = fast_pow(playerCards.second, PlayerKeys[j].second, P);
            }
            //Расшифровка своим ключем в последнюю очередь
            playerCards.first = fast_pow(playerCards.first, PlayerKeys[player_index].second, P);
            playerCards.second = fast_pow(playerCards.second, PlayerKeys[player_index].second, P);

            //Возвращаем две строки со значениями и мастями карт игрока player_index
            playerCardsString.first = MapCard[playerCards.first];
            playerCardsString.second = MapCard[playerCards.second];

            return playerCardsString;
        }

        std::vector<std::string> deal_cards_table()
        {
            if(errors)
                return {""};

            // std::vector<uint64_t> tableCards;
            std::vector<std::string> tableCardsString;
            std::size_t index_table = NumPlayers * 2;   //карты после последнего игрока
            uint64_t card;

            for(std::size_t i = 0; i < NUMBER_TABLE_CARDS; ++i)
            {
                card = deck[index_table + i];
                for(std::size_t j = 0; j < NumPlayers; ++j)
                    card = fast_pow(card, PlayerKeys[j].second, P);
                tableCardsString.push_back(MapCard[card]);
            }
            return tableCardsString;
        }


};

class GraphicPocker
{
    private:
        PokerGame poker;
        std::size_t NumPlayers;
        std::vector<std::pair<std::string, std::string>> PlayerHands;
        std::vector<std::string> TableCards;
        bool errors;

        sf::RenderWindow window;
        sf::Font font;

        void initial_game()
        {
            poker.encrypt_deck();

            for(std::size_t i = 0; i < NumPlayers; ++i)
                PlayerHands.push_back(poker.deal_cards(i));

            TableCards = poker.deal_cards_table();
        }

        void draw_card(int x, int y, std::string card)
        {
            //Прямоугольник карты
            sf::RectangleShape cardRect(sf::Vector2f(50, 70));
            cardRect.setPosition(x, y);
            cardRect.setFillColor(sf::Color::White);
            cardRect.setOutlineThickness(2);
            cardRect.setOutlineColor(sf::Color::Black);
            window.draw(cardRect);

            //Текст карты
            sf::Text cardText;
            cardText.setFont(font);
            cardText.setCharacterSize(18);
            cardText.setString(sf::String::fromUtf8(card.begin(), card.end()));


            // Цвет в зависимости от масти
            if(card.find("♥") != std::string::npos || card.find("♦") != std::string::npos)
                cardText.setFillColor(sf::Color::Red);
            else
                cardText.setFillColor(sf::Color::Black);

            cardText.setPosition(x + 8, y + 5);
            window.draw(cardText);
        }

        void draw_game()
        {
            int x, y;
            for(std::size_t i = 0; i < NUMBER_TABLE_CARDS; ++i)
                draw_card(300 + i * 60, 250, TableCards[i]);

            for(std::size_t i = 0; i < NumPlayers; ++i)
            {
                x = 100 + i * 150;
                y = 450;

                //Рисуем метку игрока
                sf::Text playerText;
                playerText.setFont(font);
                playerText.setString("Player " + std::to_string(i + 1));
                playerText.setCharacterSize(20);
                playerText.setFillColor(sf::Color::White);
                playerText.setPosition(x, y - 30);
                window.draw(playerText);

                // Рисуем карты i-ого игрока
                draw_card(x, y, PlayerHands[i].first);
                draw_card(x + 40, y, PlayerHands[i].second);
            }

            // Рисуем заголовок
            sf::Text title;
            title.setFont(font);
            title.setString("Mental Poker - Texas Hold'em");
            title.setCharacterSize(24);
            title.setFillColor(sf::Color::White);
            title.setPosition(250, 50);
            window.draw(title);
        }

    public:
        GraphicPocker(std::size_t number_of_players, std::size_t number_of_cards) : poker(number_of_players, number_of_cards), NumPlayers(number_of_players)
        {
            errors = false;
            if(poker.get_errors())
            {
                std::cerr << "Ошибка при создании игры\n";
                errors = true;
                return;
            }
            if(number_of_players > 6)
            {
                std::cerr << "Максимум 6 игроков\n";
                number_of_players = 6;
            }

            window.create(sf::VideoMode(1000, 600), "Mental Poker - Texas Hold'em");
            if(!font.loadFromFile("/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf"))
                std::cerr << "Failed to load font" << std::endl;

            initial_game();
        }

        void run()
        {
            while(window.isOpen())
            {
                sf::Event event;
                while(window.pollEvent(event))
                {
                    if(event.type == sf::Event::Closed)
                        window.close();
                }

                window.clear(sf::Color(0, 128, 0));

                draw_game();

                window.display();
            }
        }

        void print()
        {
            std::pair<std::string, std::string> playerCards;
            std::vector<std::string> tableCards;
            for(std::size_t i = 0; i < NumPlayers; ++i)
            {
                playerCards = poker.deal_cards(i);
                std::cout << "Игрок " << i << ": " << playerCards.first << " " << playerCards.second << "\n";
            }

            tableCards = poker.deal_cards_table();
            std::cout << "Стол: ";
            for(const auto& el : tableCards)
                std::cout << el << " ";
            std::cout << "\n";
        }
};

int main()
{
    srand(time(NULL));
    std::size_t numPlayers, numCards;

    std::cout << "Mental Poker - Texas Hold'em\n";
    std::cout << "Number of players: ";
    std::cin >> numPlayers;
    std::cout << "Number of cards: ";
    std::cin >> numCards;

    GraphicPocker poker(numPlayers, numCards);
    poker.print();
    poker.run();

    return 0;
}