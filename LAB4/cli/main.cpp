#include <exception>
#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include "sorting/GenericSort.hpp"
#include "graph/IncidenceGraph.hpp"

int readIntInput() {
    int value = 0;
    while (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a valid integer: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

double readDoubleInput() {
    double value = 0.0;
    while (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a valid number: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

std::string readTextLine(const std::string& prompt) {
    std::string text;
    std::cout << prompt;
    std::getline(std::cin, text);
    while (text.empty()) {
        std::cout << "Input cannot be empty. " << prompt;
        std::getline(std::cin, text);
    }
    return text;
}

void printMainMenu() {
    std::cout << "\n==========================================================\n"
              << "   LAB 4: GENERIC SORTING & INCIDENCE GRAPH CLI\n"
              << "==========================================================\n"
              << "1. Run Comb Sort on Custom Integer List\n"
              << "2. Add Student & Run Tournament Sort (by GPA)\n"
              << "3. Add Vertex (City) to Undirected Incidence Graph\n"
              << "4. Add Edge (Road) Between Two Vertices\n"
              << "5. Inspect Graph (Matrix, Degrees & Reverse Neighbors)\n"
              << "0. Exit\n"
              << "Select an option: ";
}

int main() {
    using namespace lab4;

    std::vector<StudentRecord> students = {
        {"Ivan", 8.2, 321701},
        {"Anna", 9.6, 321702},
        {"Dmitry", 7.5, 321701},
        {"Elena", 9.1, 321703}
    };

    IncidenceGraph<std::string> graph;
    graph.add_vertex("Minsk");
    graph.add_vertex("Brest");
    graph.add_vertex("Grodno");
    graph.add_vertex("Vitebsk");
    graph.add_edge("Minsk", "Brest");
    graph.add_edge("Minsk", "Grodno");
    graph.add_edge("Minsk", "Vitebsk");

    bool running = true;
    while (running) {
        printMainMenu();
        int choice = readIntInput();
        try {
            if (choice == 1) {
                std::cout << "How many integers do you want to sort? ";
                int count = readIntInput();
                if (count <= 0) {
                    std::cout << "[ERROR] Count must be greater than 0.\n";
                    continue;
                }
                std::vector<int> numbers;
                numbers.reserve(static_cast<size_t>(count));
                for (int i = 0; i < count; ++i) {
                    std::cout << "  Enter integer #" << (i + 1) << ": ";
                    numbers.push_back(readIntInput());
                }
                combSort(numbers.data(), numbers.size());
                std::cout << "[OK] Sorted with Comb Sort: ";
                for (int x : numbers) {
                    std::cout << x << " ";
                }
                std::cout << "\n";
            } else if (choice == 2) {
                std::string name = readTextLine("Enter student name: ");
                std::cout << "Enter student GPA (e.g. 9.4): ";
                double gpa = readDoubleInput();
                std::cout << "Enter group number (e.g. 321701): ";
                int group = readIntInput();

                students.push_back({name, gpa, group});
                tournamentSort(students);

                std::cout << "[OK] Students sorted with Tournament Sort:\n";for (const auto& s : students) {
                    std::cout << "  - " << s << "\n";
                }
            } else if (choice == 3) {
                std::string city = readTextLine("Enter new vertex (city) name: ");
                graph.add_vertex(city);
                std::cout << "[OK] Vertex '" << city << "' added to the graph!\n";
            } else if (choice == 4) {
                std::string cityA = readTextLine("Enter first vertex (city): ");
                std::string cityB = readTextLine("Enter second vertex (city): ");
                graph.add_edge(cityA, cityB);
                std::cout << "[OK] Undirected edge (" << cityA << " <-> " << cityB << ") added!\n";
            } else if (choice == 5) {
                std::cout << "\n[Undirected Incidence Graph]:\n  " << graph << "\n";
                std::string queryCity = readTextLine("Enter vertex name to inspect its degree & neighbors: ");
                std::cout << "  Degree of " << queryCity << ": " << graph.vertex_degree(queryCity) << "\n";
                std::cout << "  Neighbors of " << queryCity << " (reverse iterator): ";
                for (auto it = graph.adjacent_vertices_rbegin(queryCity); it != graph.adjacent_vertices_rend(queryCity); ++it) {
                    std::cout << *it << " ";
                }
                std::cout << "\n";
            } else if (choice == 0) {
                running = false;
                std::cout << "Exiting Lab 4 CLI. Goodbye!\n";
            } else {
                std::cout << "Unknown option. Please select 0-5.\n";
            }
        } catch (const std::exception& ex) {
            std::cout << "[GRAPH / SORT ERROR] " << ex.what() << "\n";
        }
    }
    return 0;
}
