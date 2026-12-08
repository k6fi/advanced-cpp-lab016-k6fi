#include "project/graph.h"

#include <algorithm>
#include <queue>
#include <stack>
#include <stdexcept>
#include <unordered_set>

Graph::Graph() = default;

bool Graph::empty() const noexcept {
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept {
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept {
    std::size_t count = 0;
    for (const auto& [vertex, neighbors] : adjacency_) {
        count += neighbors.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex& vertex) {
    return adjacency_.emplace(
        vertex, std::unordered_map<Vertex, int>()
    ).second;
}

bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
 if (!containsVertex(from)) {
        addVertex(from);
    }

    if (!containsVertex(to)) {
        addVertex(to);
    }

    if (containsEdge(from, to)) {
        return false;
    }

    adjacency_[from][to] = weight;

    return true;
}

bool Graph::removeVertex(const Vertex& vertex) {
    if (!containsVertex(vertex)) {
        return false;
    }

    adjacency_.erase(vertex);
    for (auto& [_, neighbors] : adjacency_) {
        neighbors.erase(vertex);
    }
    return true;
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    if (!containsVertex(from) || !containsVertex(to)) {
        return false;
    }

    if (!containsEdge(from, to)) {
        return false;
    }

    adjacency_[from].erase(to);
    return true;
}

bool Graph::containsVertex(const Vertex& vertex) const {
    return adjacency_.find(vertex) != adjacency_.end();
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    auto it = adjacency_.find(from);
    if (it == adjacency_.end()) {
        return false;
    }
    return it->second.find(to) != it->second.end();
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
    std::vector<Vertex> result;
    auto it = adjacency_.find(vertex);
    if (it != adjacency_.end()) {
        for (const auto& [neighbor, _] : it->second) {
            result.push_back(neighbor);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

int Graph::weight(const Vertex& from, const Vertex& to) const {
   if (!containsEdge(from, to)) {
        return 0;
    }

    return adjacency_.at(from).at(to);
}

std::size_t Graph::inDegree(const Vertex& vertex) const {
    std::size_t count = 0;
    for (const auto& [_, neighbors] : adjacency_) {
        if (neighbors.find(vertex) != neighbors.end()) {
            ++count;
        }
    }
    return count;
}

std::size_t Graph::outDegree(const Vertex& vertex) const {
  
    if (!containsVertex(vertex)) {
        return 0;
    }

    return adjacency_.at(vertex).size();
}

std::vector<Graph::Vertex> Graph::vertices() const {
    std::vector<Vertex> result;
    for (const auto& [vertex, _] : adjacency_) {
        result.push_back(vertex);
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const {
    std::vector<std::pair<Vertex, Vertex>> result;
    for (const auto& [from, neighbors] : adjacency_) {
        for (const auto& [to, _] : neighbors) {
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex& start) const {
  if (!containsVertex(start)) {
        throw std::out_of_range("Vertex not found");
    }

    std::vector<Vertex> result;
    std::queue<Vertex> q;
    std::unordered_set<Vertex> visited;

    q.push(start);
    visited.insert(start);

    while (!q.empty()) {
        Vertex current = q.front();
        q.pop();

        result.push_back(current);

        for (const auto& neighbor : neighbors(current)) {
            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                q.push(neighbor);
            }
        }
    }

    return result;
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    if (!containsVertex(start)) {
        throw std::out_of_range("Vertex not found");
    }

    std::unordered_map<Vertex, bool> visited;

    return dfsVisit(start, visited);
}

bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
   if (!containsVertex(from) || !containsVertex(to)) {
        return false;
    }

    std::vector<Vertex> visited = bfs(from);

    return std::find(visited.begin(), visited.end(), to) != visited.end();
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
 if (!containsVertex(from) || !containsVertex(to)) {
        return {};
    }

    const int INF = 1000000000;

    std::unordered_map<Vertex, int> distance;
    std::unordered_map<Vertex, Vertex> previous;
    std::unordered_map<Vertex, bool> visited;

    std::vector<Vertex> allVertices = vertices();

   
    for (const auto& vertex : allVertices) {
        distance[vertex] = INF;
        visited[vertex] = false;
    }

    distance[from] = 0;

   
    while (true) {

        Vertex current;
        int smallest = INF;

       
        for (const auto& vertex : allVertices) {
            if (!visited[vertex] && distance[vertex] < smallest) {
                smallest = distance[vertex];
                current = vertex;
            }
        }

       
        if (smallest == INF) {
            break;
        }

        visited[current] = true;

        if (current == to) {
            break;
        }

    
        for (const auto& neighbor : neighbors(current)) {

            int edgeWeight = weight(current, neighbor);

            if (edgeWeight < 0) {
                throw std::invalid_argument(
                    "Dijkstra requires nonnegative weights"
                );
            }

            if (!visited[neighbor] &&
                edgeWeight <= INF - distance[current]) {

                int newDistance = distance[current] + edgeWeight;

                if (newDistance < distance[neighbor]) {
                    distance[neighbor] = newDistance;
                    previous[neighbor] = current;
                }
            }
        }
    }

  
    if (distance[to] == INF) {
        return {};
    }

    
    std::vector<Vertex> path;

    Vertex current = to;

    while (current != from) {
        path.push_back(current);

        if (previous.find(current) == previous.end()) {
            return {};
        }

        current = previous[current];
    }

    path.push_back(from);

    std::reverse(path.begin(), path.end());

    return path;
}


std::vector<std::vector<Graph::Vertex>> Graph::stronglyConnectedComponents() const {
    std::unordered_map<Vertex, bool> visited;
    std::vector<Vertex> finishOrder;

   
    for (const auto& start : vertices()) {

        if (visited[start]) {
            continue;
        }

        std::stack<std::pair<Vertex, bool>> s;

        s.push({start, false});
        visited[start] = true;

        while (!s.empty()) {

            std::pair<Vertex, bool> current = s.top();
            s.pop();

          
            if (current.second) {
                finishOrder.push_back(current.first);
                continue;
            }

           
            s.push({current.first, true});

            std::vector<Vertex> adjacent = neighbors(current.first);

          
            for (int i = static_cast<int>(adjacent.size()) - 1;
                 i >= 0; i--) {

                Vertex neighbor = adjacent[i];

                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    s.push({neighbor, false});
                }
            }
        }
    }

    Graph reversed = transpose();

 
    visited.clear();

    std::vector<std::vector<Vertex>> components;

    
    while (!finishOrder.empty()) {

        Vertex vertex = finishOrder.back();
        finishOrder.pop_back();

        if (!visited[vertex]) {

            std::vector<Vertex> component =
                reversed.dfsVisit(vertex, visited);

            std::sort(component.begin(), component.end());

            components.push_back(component);
        }
    }


    std::sort(
        components.begin(),
        components.end(),
        [](const std::vector<Vertex>& a,
           const std::vector<Vertex>& b) {
            return a.front() < b.front();
        }
    );

    return components;
}

bool Graph::isStronglyConnected() const {
   if (empty()) {
        return false;
    }

    return stronglyConnectedComponents().size() == 1;
}

std::vector<Graph::Vertex> Graph::dfsVisit(const Vertex& vertex, std::unordered_map<Vertex, bool>& visited) const {
    std::vector<Vertex> result;

    visited[vertex] = true;
    result.push_back(vertex);

    for (const auto& neighbor : neighbors(vertex)) {
        if (!visited[neighbor]) {
            std::vector<Vertex> next = dfsVisit(neighbor, visited);

            for (const auto& v : next) {
                result.push_back(v);
            }
        }
    }

    return result;
}


std::vector<Graph::Vertex> Graph::topologicalOrder() const {
  std::unordered_map<Vertex, int> indegree;

    for (const auto& vertex : vertices()) {
        indegree[vertex] = 0;
    }

    for (const auto& [from, to] : edges()) {
        indegree[to]++;
    }

    std::queue<Vertex> q;

    for (const auto& vertex : vertices()) {
        if (indegree[vertex] == 0) {
            q.push(vertex);
        }
    }

    std::vector<Vertex> result;

    while (!q.empty()) {
        Vertex current = q.front();
        q.pop();

        result.push_back(current);

        for (const auto& neighbor : neighbors(current)) {
            indegree[neighbor]--;

            if (indegree[neighbor] == 0) {
                q.push(neighbor);
            }
        }
    }

    if (result.size() != vertexCount()) {
        throw std::logic_error("Graph contains a cycle");
    }

    return result;
}

Graph Graph::transpose() const {
  Graph reversed;

    for (const auto& vertex : vertices()) {
        reversed.addVertex(vertex);
    }

    for (const auto& [from, to] : edges()) {
        reversed.addEdge(to, from, weight(from, to));
    }

    return reversed;
}

