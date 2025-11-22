//Доказательство с нулевым знанием для раскраски графа
#include <iostream>
#include <vector>
#include <fstream>
#include <unordered_map>
#include <algorithm>
#include <random>
#include "algorithms_for_rgr.hpp"

#define COLORS_NUM 3

//Инициализируется из файла graph.txt
class Graph
{
    private:
        uint peaks_num;
        uint edges_num;
        std::vector<std::pair<uint, uint>> edges;
        std::vector<uint> colors;   //{0, 1, 2} = {red, blue, yellow}

        void init_peaks_num(std::ifstream &fp)
        {
            fp >> peaks_num;
            fp >> edges_num;
        }

        void init_edges(std::ifstream &fp)
        {
            uint first, second;
            for(uint i = 0; i < edges_num; ++i)
            {
                fp >> first;
                fp >> second;
                edges.push_back({first, second});
            }
        }

        void init_colors(std::ifstream &fp)
        {
            // char c_str[20];
            std::string str, str_num;
            std::size_t index_start, index_end;
            std::getline(fp, str);
            for(uint i = 0; i < peaks_num; ++i)
            {
                index_start = 0;
                std::getline(fp, str);
                index_start = str.find_first_of(' ', index_start);
                index_start = str.find_first_not_of(' ', index_start);
                index_end = str.find_first_of(' ', index_start);
                if(index_end == std::string::npos)
                    index_end = str.length();
                str_num = str.substr(index_start, index_end - index_start);
                colors.push_back(std::stoi(str_num));
            }
        }

    public:
        Graph(std::string filename)
        {
            std::ifstream fp(filename);
            if(!fp.is_open())
            {
                std::cerr << "Ошибка при открытии файла \"" << filename << "\"\n";
                return;
            }
            init_peaks_num(fp);
            init_edges(fp);
            init_colors(fp);
            fp.close();
        }

        uint get_peaks_num() const {return peaks_num;}
        uint get_edges_num() const {return edges_num;}
        //Возвращает код цвета {0, 1, 2}
        uint get_color(uint peak_number) const {return (peak_number < peaks_num && peak_number >= 0) ? colors[peak_number] : -1;}
        std::pair<uint, uint> get_edge(uint edge_number) const
        {
            std::pair<uint, uint> res = {-1, -1};
            if(edge_number < edges_num && edge_number >= 0)
                res = edges[edge_number];
            return res;
        }
        void print()
        {
            std::cout << "Peaks: " << peaks_num << "\n";
            std::cout << "Edges: " << edges_num << "\n";
            for(const auto& item : edges)
                std::cout << "{" << item.first << ", " << item.second << "}\n";
        }
};

class Alice
{
    private:
        Graph graph;
        std::vector<uint> rearranging_colors;
        std::vector<u_int64_t> Z_vec;
        std::vector<u_int64_t> N_vec;
        std::vector<u_int64_t> c_vec;
        std::vector<u_int64_t> d_vec;

        void generate_Z()
        {
            uint peaks_num = graph.get_peaks_num();
            uint color;
            for(uint i = 0; i < peaks_num; ++i)
            {
                Z_vec.push_back(myrand(0xFFFFFFFFFFFF, __LONG_LONG_MAX__));
                //зануление последних двух бит
                Z_vec[i] &= ~(0b11);
                //получение цвета ненастоящего для данной вершины
                color = rearranging_colors[graph.get_color(i)];
                Z_vec[i] |= color;

                Z_vec[i] = fast_pow(Z_vec[i], d_vec[i], N_vec[i]);
            }
        }

        void generate_RSA()
        {
            uint peaks_num = graph.get_peaks_num();
            long long N, c, d;
            for(uint i = 0; i < peaks_num; ++i)
            {
                generate_RSA_parameters(&N, &d, &c, 100000000, 900000000);
                N_vec.push_back(static_cast<u_int64_t>(N));
                d_vec.push_back(static_cast<u_int64_t>(d));
                c_vec.push_back(static_cast<u_int64_t>(c));
            }
        }

        //проверка, что вектор сопоставления цветов перемешан
        bool is_colors_rearranging()
        {
            for(std::size_t i = 0; i < rearranging_colors.size(); ++i)
            {
                if(rearranging_colors[i] != i)
                    return true;
            }
            return false;
        }

    public:
        Alice(std::string filename) : graph(filename)
        {
            std::random_device rd;
            std::mt19937 g(rd());
            generate_RSA();
            //перемешивание цветов
            for(uint i = 0; i < COLORS_NUM; ++i)
                rearranging_colors.push_back(i);
            do std::shuffle(rearranging_colors.begin(), rearranging_colors.end(), g); while(is_colors_rearranging());
            generate_Z();
        }

        std::vector<u_int64_t> get_Z_vec() const { return Z_vec; }
        std::vector<u_int64_t> get_N_vec() const { return N_vec; }
        //получение c ключей для двух вершин желаемого ребра {{номер вершины: c}, {номер вершины: c}}
        std::pair<std::pair<uint, u_int64_t>, std::pair<uint, u_int64_t>> get_C_pair(uint edge_num) const
        {
            std::pair<u_int64_t, u_int64_t> Cs;
            std::pair<uint, uint> peaks;
            std::pair<std::pair<uint, u_int64_t>, std::pair<uint, u_int64_t>> result = {{-1, -1}, {-1, -1}};

            peaks = graph.get_edge(edge_num);
            if(peaks.first == UINT32_MAX && peaks.second == UINT32_MAX)
            {
                std::cerr << "Недопустимый номер ребра\n";
                return result;
            }
            Cs.first = c_vec[peaks.first];
            Cs.second = c_vec[peaks.second];
            //заполнение результат и возврат из метода
            result.first.first = peaks.first;
            result.second.first = peaks.second;
            result.first.second = Cs.first;
            result.second.second = Cs.second;

            return result;
        }
        uint get_edges_num() const {return graph.get_edges_num();}
};

class Bob
{
    private:
        std::vector<u_int64_t> Z_vec;
        std::vector<u_int64_t> N_vec;
    public:
        Bob(const std::vector<u_int64_t>& Z, const std::vector<u_int64_t>& N) : Z_vec(Z), N_vec(N) {}
        bool check_graph(const Alice& a, uint count)
        {
            uint edge_num;
            std::pair<std::pair<uint, u_int64_t>, std::pair<uint, u_int64_t>> C_params;
            u_int64_t r_first, r_second;
            if(count > a.get_edges_num())
            {
                std::cerr << "Число " << count << " превышает количество ребер графа (" << a.get_edges_num() << ")\n";
                return false;
            }
            for(uint i = 0; i < count; ++i)
            {
                uint color_first = 0, color_second = 0;
                edge_num = myrand(0, a.get_edges_num() - 1);
                C_params = a.get_C_pair(edge_num);
                //Получение исходных r для выявления цвета вершин
                r_first = fast_pow(Z_vec[C_params.first.first], C_params.first.second, N_vec[C_params.first.first]);
                r_second = fast_pow(Z_vec[C_params.second.first], C_params.second.second, N_vec[C_params.second.first]);
                color_first = r_first & 0b11;
                color_second = r_second & 0b11;
                if(color_first == color_second)
                    return false;
            }
            return true;
        }
};

int main()
{
    srand(time(NULL));
    std::string filename = "graph.txt";
    Alice a(filename);
    Bob b(a.get_Z_vec(), a.get_N_vec());
    if(b.check_graph(a, 30))
        std::cout << "Graph true\n";
    else
        std::cout << "Graph false\n";
    return 0;
}