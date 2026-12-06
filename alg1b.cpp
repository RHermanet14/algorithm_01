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

    std::pair<int, std::vector<T>> get_main_point_weighted() {
        // Return the point(s) with the most connections
        // direct connections = 3 pts, secondary connections = 2, tertiary connections = 1
        std::unordered_map<T, int> num_connections;
        std::vector<T> repeat_points;
        for (auto const& key : map) {
            num_connections[key.first] = key.second.size() * 3;
            for(auto const& con : key.second) {
                repeat_points.push_back(con);
                for(auto const& con2 : map[con]) {
                    if (std::find(repeat_points.begin(), repeat_points.end(), con2) == repeat_points.end()) { // Not a repeat
                        num_connections[key.first] += 2;
                        repeat_points.push_back(con2);
                        for (auto const& con3 : map[con2]) { // 1 pt; each of the connection's connection's connections
                            if (std::find(repeat_points.begin(), repeat_points.end(), con3) == repeat_points.end()) {
                                num_connections[key.first] += 1;
                                repeat_points.push_back(con3);
                            }
                        }
                    }
                }
            }
            repeat_points.clear(); // Reset for next point
        }

        std::vector<T> result;
        int max_connections = 0;
        for (auto const& n : num_connections) {
            if (n.second > max_connections) {
                result.clear();
                max_connections = n.second;
                result.push_back(n.first);
            } else if (n.second == max_connections) {
                result.push_back(n.first);
            }
        }
        return std::pair<int, std::vector<T>> (max_connections, result);
    }

    std::pair<bool, int> point_distance(T A, T B, std::vector<T>& repeat_points) {
        // Returns the minimum distance between 2 points, or -1 if they don't connect

        if (A == B) return std::pair<bool, int> (true, 0);
        repeat_points.push_back(A);
        bool point_found = false;
        int min_steps = -1;
        for (auto const& p : map[A]) {
            if (std::find(repeat_points.begin(), repeat_points.end(), p) == repeat_points.end()) {
                //if not in repeat points
                std::pair<bool, int> result = point_distance(p, B, repeat_points);

                if (result.first) {
                    result.second += 1;
                    point_found = true;
                    if (min_steps == -1 || result.second < min_steps) {
                        min_steps = result.second;
                    }
                }
            }
        }
        repeat_points.pop_back();

        return std::pair<bool, int> (point_found, min_steps);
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