# Generic Programming: Sorting and Containers (PPOIS — Lab Assignment #4)

## Variant Specification
- **Task 1 (Variant 3):** Generic **Comb Sort** and **Tournament Sort** supporting both C-style arrays (`T*`) and `std::vector<T>`, customizable comparators (`std::less<T>` by default), built-in types, and a user-defined `StudentRecord` class.
- **Task 2 (Variant 2.1.3):** Generic **Undirected Graph represented by an Incidence Matrix** (`lab4::IncidenceGraph<T>`) with full STL-compatible bidirectional iterators (`vertex`, `edge`, `incident_edge`, `adjacent_vertex`), `const` and `reverse` variants, iterator-based element removal, comparison operators, `operator<<` using `std::for_each`, and custom exception hierarchy.

## Project Structure
- `include/sorting/GenericSort.hpp` — `combSort`, `tournamentSort`, and `StudentRecord`
- `include/graph/IncidenceGraph.hpp` — `IncidenceGraph<T>` template container and STL bidirectional iterators
- `cli/main.cpp` — Console demonstration program
- `tests/Lab4Tests.cpp` — Automated unit tests (> 90% line coverage)
- `Doxyfile` — Doxygen API documentation configuration
