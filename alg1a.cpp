#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <unordered_map>
#include <vector>
#include <utility>
#include <algorithm>

template <typename T>
struct point {
    // Contains the value of the point, and all of the points connections
    // Think of it like a linked list with multiple doubly linked connections
    T data;
    std::vector<point*> connections;
    point(T val) : data(val) {}
};

template <typename T>
class network { // A network of points
private:
    std::vector<point<T>*> points;

public:
    network(std::istream& file) {
        std::string line;
        while (std::getline(file, line)) {
            T temp, key;
            std::stringstream line_stream(line);
        
            line_stream >> key;
            auto find_key = std::find_if(points.begin(), points.end(), [key](point<T>* point){return key == point->data;});
            bool repeat_key = (find_key != points.end());
            point<T>* p = repeat_key ? *find_key : new point(key);
                
            while (line_stream >> temp) {
                auto con = std::find_if(points.begin(), points.end(), [temp](point<T>* point){return temp == point->data;});
                if (con != points.end()) { // if temp is already a key
                    // Add point key to con.connections
                    (*con)->connections.push_back(p);
                    p->connections.push_back(*con);
                } else {
                    // Create a new point and add key
                    point<T>* p2 = new point(temp);      
                    p2->connections.push_back(p);
                    p->connections.push_back(p2);
                    points.push_back(p2);
                }   
            }
            if (!repeat_key)
                points.push_back(p);
        }
    }

    void print_all_connections() {
        std::ofstream ofile("output_a.txt"); // open output_a.txt for output
        for (auto const& i : points) {
            std::cout << i->data << ' ';
            ofile << i->data << ' ';
            for (auto const& j : i->connections) {
                std::cout << j->data << ' ';
                ofile << j->data << ' ';
            }
            std::cout << '\n';
            ofile << '\n';
        }
        ofile.close();
    }
    
    void print_point_connections(T key) {
        std::ofstream ofile("output_a.txt"); // open output_a.txt for output
        auto p = std::find_if(points.begin(), points.end(), [key](point<T>* point){return key == point->data;});
        if (p == points.end()) return; // point does not exist in network
        for (auto const& i : (*p)->connections) {
            std::cout << i->data << ' ';
            ofile << i->data << ' ';
        }
        std::cout << '\n';
        ofile << '\n';
        ofile.close();
    }

    void add_point(point<T>* p) {
        for (auto const& con : p->connections) {
            con->connections.push_back(p);
        }
    }
    
    void remove_point(point<T>* p) {
        for (auto const& con : p->connections) {
            con->connections.erase(std::remove(con->connections.begin(), con->connections.end(), p), con->connections.end());
            p->connections.erase(std::remove(p->connections.begin(), p->connections.end(), con), p->connections.end());
        }
        delete(p);
    }

    point<T>* get_point(T key) {
        auto p = std::find_if(points.begin(), points.end(), [key](point<T>* point){return key == point->data;});
        return p == points.end() ? NULL : *p;
    }

    void set_point(point<T>* p, std::vector<point<T>*> new_con) {
        for (auto const& con : p->connections) {
            con->connections.erase(std::remove(con->connections.begin(), con->connections.end(), p), con->connections.end());
            p->connections.erase(std::remove(p->connections.begin(), p->connections.end(), con), p->connections.end());
        }
        for (auto const& con : new_con) {
            con->connections.push_back(p);
            p->connections.push_back(con);
        }
    }

    void connect(point<T>* p1, point<T>* p2) {
        auto con1 = std::find(p1->connections.begin(), p1->connections.end(), p2);
        auto con2 = std::find(p2->connections.begin(), p2->connections.end(), p1);
        if (con1 == p1->connections.end()) {
            // Add p2 to p1
            p1->connections.push_back(p2);
        }
        if (con2 == p2->connections.end()) {
            // Add p1 to p2
            p2->connections.push_back(p1);
        }
    }

    int get_size() {
        //include vector of points?
        std::size_t memory_allocated = 0;
        for (auto const& point : points) {
            memory_allocated += (point->connections.size() * sizeof(*point)) + sizeof(T);
        }
        
        return memory_allocated;
    }

    std::pair<int, std::vector<T>> get_main_point_weighted() {
        // Return the point(s) with the most connections
        // direct connections = 3 pts, secondary connections = 2, tertiary connections = 1
        std::unordered_map<T, int> num_connections;
        for(auto const& p : points) { // each point
            std::vector<point<T>*> repeat_points;
            num_connections[p->data] = p->connections.size() * 3;
            repeat_points.push_back(p);
            for (auto const& con : p->connections) { // 3 pts; each connection
                repeat_points.push_back(con);
                for (auto const& con2 : con->connections) { // 2 pts; each of the connection's connections
                    if (std::find(repeat_points.begin(), repeat_points.end(), con2) == repeat_points.end()) { // Not a repeat
                        num_connections[p->data] += 2;
                        repeat_points.push_back(con2);
                        for (auto const& con3 : con2->connections) { // 1 pt; each of the connection's connection's connections
                            if (std::find(repeat_points.begin(), repeat_points.end(), con3) == repeat_points.end()) {
                                num_connections[p->data] += 1;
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

    std::pair<int, std::vector<T>> get_main_point_unweighted() {
        // Return the point(s) with the most connections
        // Only connections in the point's array
        std::vector<T> result;
        int max_connections = 0;
        for (auto const& point : points) {
            int num_connections = point->connections.size();
            if (num_connections > max_connections) {
                // Replace result
                result.clear();
                max_connections = num_connections;
                result.push_back(point->data);
            } else if (num_connections == max_connections) {
                // Add to result
                result.push_back(point->data);
            }
        }
        return std::pair<int, std::vector<T>> (max_connections, result);
    }

    std::pair<bool, int> point_distance(point<T>* A, point<T>* B, std::vector<point<T>*>& repeat_points) {
        // Returns the minimum distance between 2 points, or -1 if they don't connect

        if (A == B) return std::pair<bool, int> (true, 0);
        repeat_points.push_back(A);
        bool point_found = false;
        int min_steps = -1;
        for (auto const& p : A->connections) {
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

    ~network() { // Will need to implement if memory is allocated
        for (auto const& i : points) {
            delete(i);
        }
        points.clear();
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

    //std::cout << "Enter a num to check its connections: ";
    //int temp = 0;
    //std::cin >> temp;
    //n.print_point_connections(temp);
    
    //n.print_all_connections();
   // std::cout << "The network is " << n.get_size() << " bytes big.\n";
   // std::pair<int, std::vector<int>> data = n.get_main_point_weighted();
   // std::cout << "The most important point(s) are ";
   // for (int num : data.second) {
   //     std::cout << num << " ";
   // }
   // std::cout << "with " << data.first << " connections";
    
    std::vector<point<int>*> repeat_points;
    std::cout << n.point_distance(n.get_point(94),n.get_point(91), repeat_points).second << '\n';

    return 0;
}