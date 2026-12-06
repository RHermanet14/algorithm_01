#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <unordered_map>
#include <vector>
#include <utility>
#include <algorithm>

template <typename T>
class network {
private:
    std::unordered_map<T, std::vector<T>> map;
public:
    network(std::istream& file) {
        std::string line;
        while (std::getline(file, line)) { // Generate data table
            T temp, key;
            std::vector<T> values;
            std::stringstream line_stream(line);
        
            line_stream >> key;
            while (line_stream >> temp) {
                map[key].push_back(temp);
                map[temp].push_back(key); // Add key as a connection in the values node
            }
        }  
    }

    void print_map() {
        std::ofstream ofile("output_b.txt"); // open output_b.txt for output
    
        // Print to both stdout and output.txt
        for (auto const& i : map) {
            std::cout << i.first << ' ';
            ofile << i.first << ' ';
            for (auto const& j : i.second) {
                std::cout << j << ' ';
                ofile << j << ' ';
            }
            std::cout << '\n';
            ofile << '\n';
        }
        ofile.close();
        return;
    }

    int get_size() {
        std::size_t size = 0;
        for (auto const& key : map) {
            size += sizeof(key.first);
            for(auto const& value : key.second) {
                size += sizeof(value);
            }
        }
        return size;
    }
};

int main() {
    std::ifstream file("input.txt");
    if (!file) {
        std::cerr << "Error: could not open file\n";
        return 1;
    }
    network<int> n(file);
    file.close();
    
    n.print_map();
    std::cout << "The network is " << n.get_size() << " bytes big.\n";

    return 0;
}