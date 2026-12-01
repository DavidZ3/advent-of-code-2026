#include <iostream>
#include <string>
#include <fstream>
#include <unordered_map>


int main()
{
    std::ifstream f("input.txt");
    std::unordered_map<int, int> idToOcc {};

    std::string s;
    while(std::getline(f, s)) {
        idToOcc[std::stoi(s)]++;
    }

    f.close();

    std::vector<std::pair<int, int>> sortedPairs(idToOcc.begin(), idToOcc.end());

    auto dsc_cmp = [](std::pair<int, int> a, std::pair<int, int> b ){
        return a.second > b.second;
    };

    std::sort(sortedPairs.begin(), sortedPairs.end(), dsc_cmp);

    std::cout << "Part 1: " << sortedPairs.at(0).first * sortedPairs.at(1).first * sortedPairs.at(2).first << std::endl;
    std::cout << "Part 2: " << sortedPairs.at(sortedPairs.size() - 1).first
                               * sortedPairs.at(sortedPairs.size() - 2).first
                               * sortedPairs.at(sortedPairs.size() - 3).first << std::endl;
    return 0;
}