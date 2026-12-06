## Extra
- Make it a template to work with any {VARIABLE, VARIABLE[]} hashmap
- Add a relationship diagram for visual aid of the data
# Changes planned
- Switch from std::unordered_map to just the network class
- Pass std::ifstream into network constructor
- Change network.connections from std::pair to just std::vector representing all connections between points
### 11/20/26
- Will need to dynamically create new points and connect previous points if constructing network from just a filestream is desired
### 11/25/26
- Both the hash map version and the multiple linked list versions are implemented
### 11/26/26
- Version B requires significantly less memory than version A, but I probably didn't do version B correct because it seems no one online can agree on how to calculate the size of an unordered_map. Happy Thanksgiving.
### 11/27/26
- Made into template. Will want to try with real data and visualize it.
### 12/05/26
- Implementing functions from 1a into 1b while I figure out what to do next.