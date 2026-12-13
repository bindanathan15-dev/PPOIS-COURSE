#ifndef INCIDENCE_GRAPH_HPP
#define INCIDENCE_GRAPH_HPP

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <ostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace lab4 {

class GraphException : public std::runtime_error {
public:
    explicit GraphException(const std::string& msg) : std::runtime_error(msg) {}
};

class VertexNotFoundException : public GraphException {
public:
    explicit VertexNotFoundException(const std::string& msg) : GraphException(msg) {}
};

class EdgeNotFoundException : public GraphException {
public:
    explicit EdgeNotFoundException(const std::string& msg) : GraphException(msg) {}
};

class DuplicateElementException : public GraphException {
public:
    explicit DuplicateElementException(const std::string& msg) : GraphException(msg) {}
};

template <typename T>
class IncidenceGraph {
public:
    using value_type = T;
    using size_type = std::size_t;
    using edge_type = std::pair<T, T>;

private:
    std::vector<T> vertices_;
    std::vector<std::vector<int>> incidenceMatrix_;

    size_type findVertexIndex(const T& v) const {
        for (size_type i = 0; i < vertices_.size(); ++i) {
            if (vertices_[i] == v) return i;
        }
        return vertices_.size();
    }

    std::pair<size_type, size_type> getEdgeEndpointIndices(size_type edgeIdx) const {
        size_type first = vertices_.size();
        size_type second = vertices_.size();
        for (size_type r = 0; r < vertices_.size(); ++r) {
            if (incidenceMatrix_[r][edgeIdx] != 0) {
                if (first == vertices_.size()) first = r;
                else { second = r; break; }
            }
        }
        return {first, second};
    }

    size_type findEdgeIndex(size_type uIdx, size_type vIdx) const {
        if (vertices_.empty() || incidenceMatrix_.empty()) return 0;
        size_type numEdges = incidenceMatrix_[0].size();
        for (size_type e = 0; e < numEdges; ++e) {
            if (incidenceMatrix_[uIdx][e] != 0 && incidenceMatrix_[vIdx][e] != 0) return e;
        }
        return numEdges;
    }

public:
    template <bool IsConst>
    class BasicVertexIterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = typename std::conditional<IsConst, const T*, T*>::type;
        using reference = typename std::conditional<IsConst, const T&, T&>::type;
        using GraphPtr = typename std::conditional<IsConst, const IncidenceGraph*, IncidenceGraph*>::type;

    private:
        GraphPtr graph_;
        size_type index_;
        friend class IncidenceGraph;

    public:
        BasicVertexIterator(GraphPtr graph = nullptr, size_type index = 0) : graph_(graph), index_(index) {}

        template <bool OtherConst, typename = typename std::enable_if<IsConst && !OtherConst>::type>
        BasicVertexIterator(const BasicVertexIterator<OtherConst>& other) : graph_(other.graph_), index_(other.index_) {}

        reference operator*() const { return graph_->vertices_[index_]; }
        pointer operator->() const { return &(graph_->vertices_[index_]); }
        BasicVertexIterator& operator++() { ++index_; return *this; }
        BasicVertexIterator operator++(int) { BasicVertexIterator tmp = *this; ++(*this); return tmp; }
        BasicVertexIterator& operator--() { --index_; return *this; }
        BasicVertexIterator operator--(int) { BasicVertexIterator tmp = *this; --(*this); return tmp; }
        bool operator==(const BasicVertexIterator& other) const { return graph_ == other.graph_ && index_ == other.index_; }
        bool operator!=(const BasicVertexIterator& other) const { return !(*this == other); }
    };

    using vertex_iterator = BasicVertexIterator<false>;
    using const_vertex_iterator = BasicVertexIterator<true>;
    using reverse_vertex_iterator = std::reverse_iterator<vertex_iterator>;
    using const_reverse_vertex_iterator = std::reverse_iterator<const_vertex_iterator>;

    class EdgeIterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = std::pair<T, T>;
        using difference_type = std::ptrdiff_t;
        using pointer = const value_type*;
        using reference = value_type;

    private:
        const IncidenceGraph* graph_;
        size_type edgeIndex_;
        mutable value_type cachedPair_;
        friend class IncidenceGraph;

    public:
        EdgeIterator(const IncidenceGraph* graph = nullptr, size_type edgeIndex = 0)
            : graph_(graph), edgeIndex_(edgeIndex) {}

        reference operator*() const {
            auto ep = graph_->getEdgeEndpointIndices(edgeIndex_);
            cachedPair_ = std::make_pair(graph_->vertices_[ep.first], graph_->vertices_[ep.second]);
            return cachedPair_;
        }
        pointer operator->() const { operator*(); return &cachedPair_; }
        EdgeIterator& operator++() { ++edgeIndex_; return *this; }
        EdgeIterator operator++(int) { EdgeIterator tmp = *this; ++(*this); return tmp; }
        EdgeIterator& operator--() { --edgeIndex_; return *this; }
        EdgeIterator operator--(int) { EdgeIterator tmp = *this; --(*this); return tmp; }
        bool operator==(const EdgeIterator& other) const { return graph_ == other.graph_ && edgeIndex_ == other.edgeIndex_; }
        bool operator!=(const EdgeIterator& other) const { return !(*this == other); }
    };

    using edge_iterator = EdgeIterator;
    using const_edge_iterator = EdgeIterator;
    using reverse_edge_iterator = std::reverse_iterator<edge_iterator>;
    using const_reverse_edge_iterator = std::reverse_iterator<const_edge_iterator>;

    class IncidentEdgeIterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = std::pair<T, T>;
        using difference_type = std::ptrdiff_t;
        using pointer = const value_type*;
        using reference = value_type;

    private:
        const IncidenceGraph* graph_;
        size_type vertexIndex_;
        size_type edgeIndex_;
        mutable value_type cachedPair_;

        void advanceToValid() {
            size_type n = graph_->edge_count();
            while (edgeIndex_ < n && graph_->incidenceMatrix_[vertexIndex_][edgeIndex_] == 0) ++edgeIndex_;
        }
        void retreatToValid() {
            while (edgeIndex_ > 0 && graph_->incidenceMatrix_[vertexIndex_][edgeIndex_ - 1] == 0) --edgeIndex_;
            if (edgeIndex_ > 0) --edgeIndex_;
        }

    public:
        IncidentEdgeIterator(const IncidenceGraph* graph = nullptr, size_type vIdx = 0, size_type eIdx = 0, bool fwd = true)
            : graph_(graph), vertexIndex_(vIdx), edgeIndex_(eIdx) {
            if (graph_ != nullptr && fwd) advanceToValid();
        }

        reference operator*() const {
            auto ep = graph_->getEdgeEndpointIndices(edgeIndex_);
            cachedPair_ = std::make_pair(graph_->vertices_[ep.first], graph_->vertices_[ep.second]);
            return cachedPair_;
        }
        pointer operator->() const { operator*(); return &cachedPair_; }
        IncidentEdgeIterator& operator++() { ++edgeIndex_; advanceToValid(); return *this; }
        IncidentEdgeIterator operator++(int) { IncidentEdgeIterator tmp = *this; ++(*this); return tmp; }
        IncidentEdgeIterator& operator--() { retreatToValid(); return *this; }
        IncidentEdgeIterator operator--(int) { IncidentEdgeIterator tmp = *this; --(*this); return tmp; }
        bool operator==(const IncidentEdgeIterator& other) const {
            return graph_ == other.graph_ && vertexIndex_ == other.vertexIndex_ && edgeIndex_ == other.edgeIndex_;
        }
        bool operator!=(const IncidentEdgeIterator& other) const { return !(*this == other); }
    };

    using incident_edge_iterator = IncidentEdgeIterator;
    using const_incident_edge_iterator = IncidentEdgeIterator;
    using reverse_incident_edge_iterator = std::reverse_iterator<incident_edge_iterator>;
    using const_reverse_incident_edge_iterator = std::reverse_iterator<const_incident_edge_iterator>;
    template <bool IsConst>
    class BasicAdjacentVertexIterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = typename std::conditional<IsConst, const T*, T*>::type;
        using reference = typename std::conditional<IsConst, const T&, T&>::type;
        using GraphPtr = typename std::conditional<IsConst, const IncidenceGraph*, IncidenceGraph*>::type;

    private:
        GraphPtr graph_;
        size_type vertexIndex_;
        size_type edgeIndex_;

        void advanceToValid() {
            size_type n = graph_->edge_count();
            while (edgeIndex_ < n && graph_->incidenceMatrix_[vertexIndex_][edgeIndex_] == 0) ++edgeIndex_;
        }
        void retreatToValid() {
            while (edgeIndex_ > 0 && graph_->incidenceMatrix_[vertexIndex_][edgeIndex_ - 1] == 0) --edgeIndex_;
            if (edgeIndex_ > 0) --edgeIndex_;
        }
        size_type getNeighborIndex() const {
            auto ep = graph_->getEdgeEndpointIndices(edgeIndex_);
            return (ep.first == vertexIndex_) ? ep.second : ep.first;
        }

    public:
        BasicAdjacentVertexIterator(GraphPtr graph = nullptr, size_type vIdx = 0, size_type eIdx = 0, bool fwd = true)
            : graph_(graph), vertexIndex_(vIdx), edgeIndex_(eIdx) {
            if (graph_ != nullptr && fwd) advanceToValid();
        }

        template <bool OtherConst, typename = typename std::enable_if<IsConst && !OtherConst>::type>
        BasicAdjacentVertexIterator(const BasicAdjacentVertexIterator<OtherConst>& other)
            : graph_(other.graph_), vertexIndex_(other.vertexIndex_), edgeIndex_(other.edgeIndex_) {}

        reference operator*() const { return graph_->vertices_[getNeighborIndex()]; }
        pointer operator->() const { return &(graph_->vertices_[getNeighborIndex()]); }
        BasicAdjacentVertexIterator& operator++() { ++edgeIndex_; advanceToValid(); return *this; }
        BasicAdjacentVertexIterator operator++(int) { BasicAdjacentVertexIterator tmp = *this; ++(*this); return tmp; }
        BasicAdjacentVertexIterator& operator--() { retreatToValid(); return *this; }
        BasicAdjacentVertexIterator operator--(int) { BasicAdjacentVertexIterator tmp = *this; --(*this); return tmp; }
        bool operator==(const BasicAdjacentVertexIterator& other) const {
            return graph_ == other.graph_ && vertexIndex_ == other.vertexIndex_ && edgeIndex_ == other.edgeIndex_;
        }
        bool operator!=(const BasicAdjacentVertexIterator& other) const { return !(*this == other); }
    };

    using adjacent_vertex_iterator = BasicAdjacentVertexIterator<false>;
    using const_adjacent_vertex_iterator = BasicAdjacentVertexIterator<true>;
    using reverse_adjacent_vertex_iterator = std::reverse_iterator<adjacent_vertex_iterator>;
    using const_reverse_adjacent_vertex_iterator = std::reverse_iterator<const_adjacent_vertex_iterator>;

    IncidenceGraph() = default;
    IncidenceGraph(const IncidenceGraph& other) = default;
    IncidenceGraph& operator=(const IncidenceGraph& other) = default;
    ~IncidenceGraph() = default;

    bool empty() const { return vertices_.empty(); }
    void clear() { vertices_.clear(); incidenceMatrix_.clear(); }
    size_type vertex_count() const { return vertices_.size(); }
    size_type edge_count() const { return incidenceMatrix_.empty() ? 0 : incidenceMatrix_[0].size(); }

    bool has_vertex(const T& v) const { return findVertexIndex(v) < vertices_.size(); }
    bool has_edge(const T& u, const T& v) const {
        size_type uIdx = findVertexIndex(u);
        size_type vIdx = findVertexIndex(v);
        if (uIdx >= vertices_.size() || vIdx >= vertices_.size() || uIdx == vIdx) return false;
        return findEdgeIndex(uIdx, vIdx) < edge_count();
    }

    size_type vertex_degree(const T& v) const {
        size_type idx = findVertexIndex(v);
        if (idx >= vertices_.size()) throw VertexNotFoundException("Vertex not found.");
        size_type deg = 0;
        for (int val : incidenceMatrix_[idx]) if (val != 0) ++deg;
        return deg;
    }

    size_type edge_degree(const T& u, const T& v) const {
        if (!has_edge(u, v)) throw EdgeNotFoundException("Edge not found.");
        return vertex_degree(u) + vertex_degree(v) - 2;
    }

    void add_vertex(const T& v) {
        if (has_vertex(v)) throw DuplicateElementException("Duplicate vertex.");
        size_type currentEdges = edge_count();
        vertices_.push_back(v);
        incidenceMatrix_.emplace_back(currentEdges, 0);
    }

    void add_edge(const T& u, const T& v) {
        size_type uIdx = findVertexIndex(u);
        size_type vIdx = findVertexIndex(v);
        if (uIdx >= vertices_.size() || vIdx >= vertices_.size()) throw VertexNotFoundException("Endpoint not found.");
        if (uIdx == vIdx) throw GraphException("Self-loops not allowed.");
        if (findEdgeIndex(uIdx, vIdx) < edge_count()) throw DuplicateElementException("Duplicate edge.");
        for (size_type r = 0; r < vertices_.size(); ++r) {
            incidenceMatrix_[r].push_back((r == uIdx || r == vIdx) ? 1 : 0);
        }
    }

    void remove_edge(const T& u, const T& v) {
        size_type uIdx = findVertexIndex(u);
        size_type vIdx = findVertexIndex(v);
        if (uIdx >= vertices_.size() || vIdx >= vertices_.size()) throw VertexNotFoundException("Vertex not found.");
        size_type eIdx = findEdgeIndex(uIdx, vIdx);
        if (eIdx >= edge_count()) throw EdgeNotFoundException("Edge does not exist.");
        for (auto& row : incidenceMatrix_) row.erase(row.begin() + static_cast<std::ptrdiff_t>(eIdx));
    }

    edge_iterator remove_edge(edge_iterator it) {
        if (it.graph_ != this || it.edgeIndex_ >= edge_count()) throw EdgeNotFoundException("Invalid edge iterator.");
        size_type idx = it.edgeIndex_;
        for (auto& row : incidenceMatrix_) row.erase(row.begin() + static_cast<std::ptrdiff_t>(idx));
        return edge_iterator(this, idx);
    }

    void remove_vertex(const T& v) {
        size_type vIdx = findVertexIndex(v);
        if (vIdx >= vertices_.size()) throw VertexNotFoundException("Vertex not found.");
        for (size_type e = edge_count(); e > 0; --e) {
            size_type col = e - 1;
            if (incidenceMatrix_[vIdx][col] != 0) {
                for (auto& row : incidenceMatrix_) row.erase(row.begin() + static_cast<std::ptrdiff_t>(col));
            }
        }
        vertices_.erase(vertices_.begin() + static_cast<std::ptrdiff_t>(vIdx));
        incidenceMatrix_.erase(incidenceMatrix_.begin() + static_cast<std::ptrdiff_t>(vIdx));
    }

    vertex_iterator remove_vertex(vertex_iterator it) {
        if (it.graph_ != this || it.index_ >= vertices_.size()) throw VertexNotFoundException("Invalid vertex iterator.");
        size_type idx = it.index_;
        T val = vertices_[idx];
        remove_vertex(val);
        return vertex_iterator(this, idx);
    }

    vertex_iterator vertices_begin() { return vertex_iterator(this, 0); }
    vertex_iterator vertices_end() { return vertex_iterator(this, vertices_.size()); }
    const_vertex_iterator vertices_begin() const { return const_vertex_iterator(this, 0); }
    const_vertex_iterator vertices_end() const { return const_vertex_iterator(this, vertices_.size()); }
    const_vertex_iterator vertices_cbegin() const { return const_vertex_iterator(this, 0); }
    const_vertex_iterator vertices_cend() const { return const_vertex_iterator(this, vertices_.size()); }
    reverse_vertex_iterator vertices_rbegin() { return reverse_vertex_iterator(vertices_end()); }
    reverse_vertex_iterator vertices_rend() { return reverse_vertex_iterator(vertices_begin()); }
    const_reverse_vertex_iterator vertices_rbegin() const { return const_reverse_vertex_iterator(vertices_end()); }
    const_reverse_vertex_iterator vertices_rend() const { return const_reverse_vertex_iterator(vertices_begin()); }

    edge_iterator edges_begin() const { return edge_iterator(this, 0); }
    edge_iterator edges_end() const { return edge_iterator(this, edge_count()); }
    const_edge_iterator edges_cbegin() const { return const_edge_iterator(this, 0); }
    const_edge_iterator edges_cend() const { return const_edge_iterator(this, edge_count()); }
    reverse_edge_iterator edges_rbegin() const { return reverse_edge_iterator(edges_end()); }
    reverse_edge_iterator edges_rend() const { return reverse_edge_iterator(edges_begin()); }

    incident_edge_iterator incident_edges_begin(const T& v) const {
        size_type idx = findVertexIndex(v);
        if (idx >= vertices_.size()) throw VertexNotFoundException("Vertex not found.");
        return incident_edge_iterator(this, idx, 0, true);
    }
    incident_edge_iterator incident_edges_end(const T& v) const {
        size_type idx = findVertexIndex(v);
        if (idx >= vertices_.size()) throw VertexNotFoundException("Vertex not found.");
        return incident_edge_iterator(this, idx, edge_count(), false);
    }
    reverse_incident_edge_iterator incident_edges_rbegin(const T& v) const { return reverse_incident_edge_iterator(incident_edges_end(v)); }
    reverse_incident_edge_iterator incident_edges_rend(const T& v) const { return reverse_incident_edge_iterator(incident_edges_begin(v)); }

    adjacent_vertex_iterator adjacent_vertices_begin(const T& v) {
        size_type idx = findVertexIndex(v);
        if (idx >= vertices_.size()) throw VertexNotFoundException("Vertex not found.");
        return adjacent_vertex_iterator(this, idx, 0, true);
    }
    adjacent_vertex_iterator adjacent_vertices_end(const T& v) {
        size_type idx = findVertexIndex(v);
        if (idx >= vertices_.size()) throw VertexNotFoundException("Vertex not found.");
        return adjacent_vertex_iterator(this, idx, edge_count(), false);
    }
const_adjacent_vertex_iterator adjacent_vertices_begin(const T& v) const {
size_type idx = findVertexIndex(v);
if (idx >= vertices_.size()) throw VertexNotFoundException("Vertex not found.");
return const_adjacent_vertex_iterator(this, idx, 0, true);
}
const_adjacent_vertex_iterator adjacent_vertices_end(const T& v) const {
size_type idx = findVertexIndex(v);
if (idx >= vertices_.size()) throw VertexNotFoundException("Vertex not found.");
return const_adjacent_vertex_iterator(this, idx, edge_count(), false);
}
reverse_adjacent_vertex_iterator adjacent_vertices_rbegin(const T& v) { return reverse_adjacent_vertex_iterator(adjacent_vertices_end(v)); }
reverse_adjacent_vertex_iterator adjacent_vertices_rend(const T& v) { return reverse_adjacent_vertex_iterator(adjacent_vertices_begin(v)); }
const_reverse_adjacent_vertex_iterator adjacent_vertices_rbegin(const T& v) const { return const_reverse_adjacent_vertex_iterator(adjacent_vertices_end(v)); }
const_reverse_adjacent_vertex_iterator adjacent_vertices_rend(const T& v) const { return const_reverse_adjacent_vertex_iterator(adjacent_vertices_begin(v)); }
bool operator==(const IncidenceGraph& other) const {
if (vertex_count() != other.vertex_count() || edge_count() != other.edge_count()) return false;
for (const auto& v : vertices_) if (!other.has_vertex(v)) return false;
for (auto it = edges_begin(); it != edges_end(); ++it) {
auto edge = *it;
if (!other.has_edge(edge.first, edge.second)) return false;
}
return true;
}
bool operator!=(const IncidenceGraph& other) const { return !(*this == other); }
bool operator<(const IncidenceGraph& other) const {
return vertex_count() != other.vertex_count() ? vertex_count() < other.vertex_count() : edge_count() < other.edge_count();
}
bool operator>(const IncidenceGraph& other) const { return other < *this; }
bool operator<=(const IncidenceGraph& other) const { return !(other < *this); }
bool operator>=(const IncidenceGraph& other) const { return !(*this < other); }
friend std::ostream& operator<<(std::ostream& os, const IncidenceGraph& g) {
os << "Vertices: [";
bool firstV = true;
std::for_each(g.vertices_begin(), g.vertices_end(), [&](const T& v) {
if (!firstV) os << ", ";
os << v;
firstV = false;
});
os << "] | Edges: [";
bool firstE = true;
std::for_each(g.edges_begin(), g.edges_end(), [&](const edge_type& e) {
if (!firstE) os << ", ";
os << "(" << e.first << " - " << e.second << ")";
firstE = false;
});
os << "]";
return os;
}
};
} // namespace lab4
#endif
