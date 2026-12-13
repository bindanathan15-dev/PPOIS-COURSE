#include <algorithm>
#include <functional>
#include <sstream>
#include <string>
#include <vector>
#include "gtest_compat.h"
#include "sorting/GenericSort.hpp"
#include "graph/IncidenceGraph.hpp"

using namespace lab4;

TEST(GenericSortTest, CombSortArraysVectorsAndCustomObjects) {
    int* nullPtr = nullptr;
    combSort(nullPtr, 0);
    int single[] = {42};
    combSort(single, 1);
    EXPECT_EQ(single[0], 42);

    int arr[] = {9, 3, 7, 1, 8, 2, 5, 4, 6};
    combSort(arr, 9);
    for (int i = 0; i < 9; ++i) {
        EXPECT_EQ(arr[i], i + 1);
    }

    std::vector<double> vec = {3.5, 1.2, 4.8, 2.1, 0.9};
    combSort(vec, std::greater<double>());
    EXPECT_DOUBLE_EQ(vec[0], 4.8);
    EXPECT_DOUBLE_EQ(vec[4], 0.9);

    std::vector<StudentRecord> emptyStudents;
    combSort(emptyStudents);
    EXPECT_TRUE(emptyStudents.empty());

    std::vector<StudentRecord> students = {
        {"Boris", 8.5, 321701},
        {"Anna", 8.5, 321702},
        {"Dmitry", 9.4, 321701},
        {"Clara", 7.1, 321703}
    };
    combSort(students);
    EXPECT_EQ(students[0].getName(), "Clara");
    EXPECT_EQ(students[1].getName(), "Anna");
    EXPECT_EQ(students[2].getName(), "Boris");
    EXPECT_EQ(students[3].getName(), "Dmitry");
    EXPECT_EQ(students[0].getGroupNumber(), 321703);
    EXPECT_DOUBLE_EQ(students[3].getGpa(), 9.4);
    EXPECT_TRUE(students[3] > students[0]);
    EXPECT_TRUE(students[0] != students[1]);
    EXPECT_TRUE(students[0] == students[0]);

    std::ostringstream oss;
    oss << students[3];
    EXPECT_TRUE(oss.str().find("Dmitry") != std::string::npos);
}

TEST(GenericSortTest, TournamentSortArraysVectorsAndCustomObjects) {
    int* nullPtr = nullptr;
    tournamentSort(nullPtr, 0);
    int single[] = {10};
    tournamentSort(single, 1);
    EXPECT_EQ(single[0], 10);

    int arr[] = {15, 4, 23, 8, 42, 16, 1};
    tournamentSort(arr, 7);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[6], 42);

    std::vector<std::string> words = {"delta", "alpha", "charlie", "bravo"};
    tournamentSort(words);
    EXPECT_EQ(words[0], "alpha");
    EXPECT_EQ(words[3], "delta");

    tournamentSort(words, std::greater<std::string>());
    EXPECT_EQ(words[0], "delta");
    EXPECT_EQ(words[3], "alpha");

    StudentRecord customArr[] = {
        {"Zoe", 9.0, 101},
        {"Max", 6.5, 102},
        {"Leo", 9.8, 101}
    };
    tournamentSort(customArr, 3);
    EXPECT_EQ(customArr[0].getName(), "Max");
    EXPECT_EQ(customArr[1].getName(), "Zoe");
    EXPECT_EQ(customArr[2].getName(), "Leo");
}

TEST(IncidenceGraphTest, CoreOperationsAndExceptions) {
    IncidenceGraph<int> g;
    EXPECT_TRUE(g.empty());
    EXPECT_EQ(g.vertex_count(), 0u);
    EXPECT_EQ(g.edge_count(), 0u);

    g.add_vertex(1);
    g.add_vertex(2);
    g.add_vertex(3);
    g.add_vertex(4);
    EXPECT_FALSE(g.empty());
    EXPECT_TRUE(g.has_vertex(1));
    EXPECT_FALSE(g.has_vertex(99));
    EXPECT_THROW(g.add_vertex(1), DuplicateElementException);

    g.add_edge(1, 2);
    g.add_edge(1, 3);
    g.add_edge(2, 3);
    g.add_edge(3, 4);
    EXPECT_EQ(g.edge_count(), 4u);
    EXPECT_TRUE(g.has_edge(1, 2));
    EXPECT_TRUE(g.has_edge(2, 1));
    EXPECT_FALSE(g.has_edge(1, 4));
    EXPECT_FALSE(g.has_edge(1, 1));
    EXPECT_FALSE(g.has_edge(1, 99));

    EXPECT_THROW(g.add_edge(1, 2), DuplicateElementException);
    EXPECT_THROW(g.add_edge(1, 1), GraphException);
    EXPECT_THROW(g.add_edge(1, 99), VertexNotFoundException);

    EXPECT_EQ(g.vertex_degree(3), 3u);
    EXPECT_EQ(g.vertex_degree(4), 1u);
    EXPECT_THROW(g.vertex_degree(99), VertexNotFoundException);

    // deg(1) = 2, deg(3) = 3 => edge_degree(1, 3) = 2 + 3 - 2 = 3
    EXPECT_EQ(g.edge_degree(1, 3), 3u);
    EXPECT_THROW(g.edge_degree(1, 4), EdgeNotFoundException);

    // Copy constructor, assignment, and comparison operators
    IncidenceGraph<int> gCopy(g);
    EXPECT_TRUE(g == gCopy);
    EXPECT_FALSE(g != gCopy);
    EXPECT_FALSE(g < gCopy);
    EXPECT_TRUE(g <= gCopy);
    EXPECT_TRUE(g >= gCopy);

    gCopy.remove_edge(3, 4);
    EXPECT_TRUE(g != gCopy);
    EXPECT_TRUE(g > gCopy);
    EXPECT_TRUE(gCopy < g);
    EXPECT_THROW(gCopy.remove_edge(3, 4), EdgeNotFoundException);
    EXPECT_THROW(gCopy.remove_edge(1, 99), VertexNotFoundException);

    gCopy = g;
    EXPECT_TRUE(g == gCopy);

    gCopy.remove_vertex(3);
    EXPECT_FALSE(gCopy.has_vertex(3));
    EXPECT_FALSE(gCopy.has_edge(1, 3));
    EXPECT_EQ(gCopy.edge_count(), 1u);
    EXPECT_THROW(gCopy.remove_vertex(3), VertexNotFoundException);

    gCopy.clear();
    EXPECT_TRUE(gCopy.empty());
}
TEST(IncidenceGraphTest, BidirectionalConstReverseIteratorsAndRemoval) {
    IncidenceGraph<std::string> g;
    g.add_vertex("A");
    g.add_vertex("B");
    g.add_vertex("C");
    g.add_vertex("D");

    g.add_edge("A", "B");
    g.add_edge("A", "C");
    g.add_edge("B", "D");

    // 1. Vertex iterators (forward, reverse, const, const reverse)
    std::vector<std::string> verts;
    for (auto it = g.vertices_begin(); it != g.vertices_end(); ++it) {
        verts.push_back(*it);
    }
    EXPECT_EQ(verts.size(), 4u);
    EXPECT_EQ(verts[0], "A");
    EXPECT_EQ(verts[3], "D");

    auto vIt = g.vertices_end();
    --vIt;
    EXPECT_EQ(*vIt, "D");
    vIt--;
    EXPECT_EQ(*vIt, "C");

    std::vector<std::string> revVerts;
    for (auto rit = g.vertices_rbegin(); rit != g.vertices_rend(); ++rit) {
        revVerts.push_back(*rit);
    }
    EXPECT_EQ(revVerts[0], "D");
    EXPECT_EQ(revVerts[3], "A");

    const IncidenceGraph<std::string>& cg = g;
    EXPECT_EQ(*cg.vertices_cbegin(), "A");
    EXPECT_EQ(*cg.vertices_rbegin(), "D");
    EXPECT_TRUE(cg.vertices_cbegin() != cg.vertices_cend());
    EXPECT_TRUE(cg.vertices_rbegin() != cg.vertices_rend());

    // 2. Edge iterators (forward, reverse, const)
    std::vector<std::pair<std::string, std::string>> edges;
    for (auto it = g.edges_begin(); it != g.edges_end(); ++it) {
        edges.push_back(*it);
    }
    EXPECT_EQ(edges.size(), 3u);
    EXPECT_EQ(edges[0].first, "A");
    EXPECT_EQ(edges[0].second, "B");

    auto eIt = g.edges_end();
    --eIt;
    EXPECT_EQ(eIt->first, "B");
    EXPECT_EQ(eIt->second, "D");

    std::vector<std::pair<std::string, std::string>> revEdges;
    for (auto rit = g.edges_rbegin(); rit != g.edges_rend(); ++rit) {
        revEdges.push_back(*rit);
    }
    EXPECT_EQ(revEdges[0].first, "B");
    EXPECT_EQ(revEdges[2].second, "B");
    EXPECT_TRUE(cg.edges_cbegin() != cg.edges_cend());

    // 3. Incident edge iterators (forward, reverse, exceptions)
    std::vector<std::pair<std::string, std::string>> incA;
    for (auto it = g.incident_edges_begin("A"); it != g.incident_edges_end("A"); ++it) {
        incA.push_back(*it);
    }
    EXPECT_EQ(incA.size(), 2u);

    auto incIt = g.incident_edges_end("A");
    --incIt;
    EXPECT_EQ(incIt->second, "C");

    std::vector<std::pair<std::string, std::string>> revIncA;
    for (auto rit = g.incident_edges_rbegin("A"); rit != g.incident_edges_rend("A"); ++rit) {
        revIncA.push_back(*rit);
    }
    EXPECT_EQ(revIncA.size(), 2u);
    EXPECT_EQ(revIncA[0].second, "C");
    EXPECT_THROW(g.incident_edges_begin("Z"), VertexNotFoundException);
    EXPECT_THROW(g.incident_edges_end("Z"), VertexNotFoundException);

    // 4. Adjacent vertex iterators (forward, reverse, const, exceptions)
    std::vector<std::string> adjA;
    for (auto it = g.adjacent_vertices_begin("A"); it != g.adjacent_vertices_end("A"); ++it) {
        adjA.push_back(*it);
    }
    EXPECT_EQ(adjA.size(), 2u);
    EXPECT_EQ(adjA[0], "B");
    EXPECT_EQ(adjA[1], "C");

    auto adjIt = g.adjacent_vertices_end("A");
    --adjIt;
    EXPECT_EQ(*adjIt, "C");

    std::vector<std::string> revAdjA;
    for (auto rit = g.adjacent_vertices_rbegin("A"); rit != g.adjacent_vertices_rend("A"); ++rit) {
        revAdjA.push_back(*rit);
    }
    EXPECT_EQ(revAdjA[0], "C");
    EXPECT_EQ(revAdjA[1], "B");

    EXPECT_EQ(*cg.adjacent_vertices_begin("A"), "B");
    EXPECT_TRUE(cg.adjacent_vertices_begin("A") != cg.adjacent_vertices_end("A"));
    EXPECT_EQ(*cg.adjacent_vertices_rbegin("A"), "C");
    EXPECT_TRUE(cg.adjacent_vertices_rbegin("A") != cg.adjacent_vertices_rend("A"));
    EXPECT_THROW(g.adjacent_vertices_begin("Z"), VertexNotFoundException);
    EXPECT_THROW(g.adjacent_vertices_end("Z"), VertexNotFoundException);
    EXPECT_THROW(cg.adjacent_vertices_begin("Z"), VertexNotFoundException);
    EXPECT_THROW(cg.adjacent_vertices_end("Z"), VertexNotFoundException);

    // 5. Stream output using std::for_each and iterators
    std::ostringstream oss;
    oss << g;
    EXPECT_TRUE(oss.str().find("Vertices: [A, B, C, D]") != std::string::npos);
    EXPECT_TRUE(oss.str().find("(A - B)") != std::string::npos);

    // 6. Removal via iterators
    auto nextEdge = g.remove_edge(g.edges_begin());
    EXPECT_EQ(g.edge_count(), 2u);
    EXPECT_EQ(nextEdge->first, "A");
    EXPECT_EQ(nextEdge->second, "C");
    EXPECT_THROW(g.remove_edge(g.edges_end()), EdgeNotFoundException);

    auto nextVert = g.remove_vertex(g.vertices_begin());
    EXPECT_EQ(g.vertex_count(), 3u);
    EXPECT_EQ(*nextVert, "B");
    EXPECT_THROW(g.remove_vertex(g.vertices_end()), VertexNotFoundException);
}
