#include <iostream>
#include <string>
#include <vector>
#include "sorting/GenericSort.hpp"
#include "graph/IncidenceGraph.hpp"

int main() {
    using namespace lab4;

    std::cout << "=== PPOIS Lab 4: Generic Sorting & Undirected Incidence Graph ===\n\n";

    // 1. Demonstrate Comb Sort & Tournament Sort on built-in and custom types
    int rawArr[] = {42, 7, 19, 3, 25, 11};
    combSort(rawArr, 6);
    std::cout << "[Comb Sort on int array]: ";
    for (int x : rawArr) std::cout << x << " ";
    std::cout << "\n";

    std::vector<StudentRecord> students = {
        {"Ivan", 8.2, 321701},
        {"Anna", 9.6, 321702},
        {"Dmitry", 7.5, 321701},
        {"Elena", 9.1, 321703}
    };
    tournamentSort(students);
    std::cout << "[Tournament Sort on StudentRecord vector]:\n";
    for (const auto& s : students) {
        std::cout << "  - " << s << "\n";
    }

    // 2. Demonstrate Undirected Incidence Graph
    IncidenceGraph<std::string> graph;
    graph.add_vertex("Minsk");
    graph.add_vertex("Brest");
    graph.add_vertex("Grodno");
    graph.add_vertex("Vitebsk");

    graph.add_edge("Minsk", "Brest");
    graph.add_edge("Minsk", "Grodno");
    graph.add_edge("Minsk", "Vitebsk");

    std::cout << "\n[Undirected Incidence Graph]:\n  " << graph << "\n";
    std::cout << "  Degree of Minsk: " << graph.vertex_degree("Minsk") << "\n";
    std::cout << "  Degree of edge (Minsk - Brest): " << graph.edge_degree("Minsk", "Brest") << "\n";

    std::cout << "  Neighbors of Minsk (reverse): ";
    for (auto it = graph.adjacent_vertices_rbegin("Minsk"); it != graph.adjacent_vertices_rend("Minsk"); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";

    return 0;
}
