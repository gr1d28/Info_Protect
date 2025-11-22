//Создает разукрашенный в 3 цвета граф с указанным количетвом вершин и ребер
//Чтобы создать правильный разукрашенный граф нужно указать количество вершин >= количество ребер
#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <unordered_set>
#include <random>

void generate_graph(std::ofstream &fp, std::size_t n, std::size_t m);

int main()
{
    std::size_t n, m;
    std::ofstream fp("graph.txt");
    if(!fp.is_open())
    {
        std::cerr << "Ошибка при создании файла graph.txt\n";
        return -1;
    }

    std::cout << "Количество вершин графа: ";
    std::cin >> n;
    if(n > 1000)
    {
        std::cerr << "Количество вершин должно быть меньше 1001\n";
        return -1;
    }

    std::cout << "Количество ребер в графе: ";
    std::cin >> m;
    if(m > (n * (n - 1)))
    {
        std::cerr << "Количество ребер не должно быть больше значения n * (n - 1) (<=" << (n * (n - 1)) << ")\n";
        return -1;
    }
    generate_graph(fp, n, m);

    fp.close();
    return 0;
}

void generating_loop(std::unordered_map<uint, std::unordered_set<uint>> &edges_map, std::vector<std::pair<uint, uint>> &edges_vec, const std::size_t &n, std::size_t &m)
{
    std::vector<uint> peaks;
    std::random_device rd;
    std::mt19937 g(rd());
    uint first, second;


    for(std::size_t i = 0; i < n; ++i)
        peaks.push_back(static_cast<uint>(i));

    //Подбираем к каждой вершине псевдослучайно вторую
    for(std::size_t i = 0; i < n; ++i)
    {
        if(m == 0)
            break;
        std::size_t index_second;
        first = static_cast<uint>(i);
        std::shuffle(peaks.begin(), peaks.end(), g);

        index_second = 0;
        second = peaks[index_second];
        if(second == first)                             //пропускаем петли
        {
            ++index_second;
            second = peaks[index_second];
        }

        if(edges_map.contains(first))
        {
            while(edges_map[first].contains(second))
            {
                ++index_second;
                if(peaks[index_second] == first)        //пропускаем петли
                    continue;
                second = peaks[index_second];
            }
        }
        edges_map[first].insert(second);
        // edges_map[second].insert(first);     для неориентированного графа
        edges_vec.push_back({first, second});
        --m;
    }
}

void generating_true_loop(std::unordered_map<uint, std::unordered_set<uint>> &edges_map, std::vector<std::pair<uint, uint>> &edges_vec, std::unordered_map<uint, uint> &colors, const std::size_t &n, std::size_t &m)
{
    std::vector<uint> peaks;
    std::random_device rd;
    std::mt19937 g(rd());
    uint first, second;


    for(std::size_t i = 0; i < n; ++i)
        peaks.push_back(static_cast<uint>(i));

    //Подбираем к каждой вершине псевдослучайно вторую неодинаковую по цвету
    for(std::size_t i = 0; i < n; ++i)
    {
        if(m == 0)
            break;
        std::size_t index_second;
        first = static_cast<uint>(i);
        std::shuffle(peaks.begin(), peaks.end(), g);

        index_second = 0;
        second = peaks[index_second];
        //пропускаем петли и одинаковые по цвету вершины
        while(second == first || colors[first] == colors[second])
        {
            ++index_second;
            second = peaks[index_second];
        }

        if(edges_map.contains(first))
        {
            while(edges_map[first].contains(second) || colors[first] == colors[second])
            {
                ++index_second;
                //пропускаем петли и одинаковые по цвету вершины
                if(peaks[index_second] == first)
                    continue;
                second = peaks[index_second];
            }
        }
        edges_map[first].insert(second);
        // edges_map[second].insert(first);     для неориентированного графа
        edges_vec.push_back({first, second});
        --m;
    }
}

void generate_graph(std::ofstream &fp, std::size_t n, std::size_t m)
{
    uint color_ptr = 0;
    std::unordered_map<uint, std::unordered_set<uint>> edges_map;
    std::vector<std::pair<uint, uint>> edges_vec;
    std::unordered_map<uint, uint> colors;
    std::size_t m_copy = m;
    bool true_graph;

    for(std::size_t i = 0; i < n; ++i)
    {
        if(color_ptr == 3)
            color_ptr = 0;
        colors[i] = color_ptr;
        ++color_ptr;
    }

    true_graph = (m <= n * 2) ? true : false;

    while(m != 0)
    {
        if(true_graph)
            generating_true_loop(edges_map, edges_vec, colors, n, m);
        else
            generating_loop(edges_map, edges_vec, n, m);
    }
    fp << n << " " << m_copy << "\n";
    for(const auto& item : edges_vec)
        fp << item.first << " " << item.second << "\n";
    for(std::size_t i = 0; i < n; ++i)
        fp << i << ": " << colors[static_cast<uint>(i)] << "\n";
}
