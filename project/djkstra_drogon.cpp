#include <iostream>
#include <cstdlib>
#include <string>
#include <vector>
#include <map>
#include <queue>
#include <limits>
#include <cmath>
#include <algorithm>
#include <memory>
#include <mutex>
#include <thread>
#include <drogon/drogon.h>
#include <drogon/HttpController.h>
#include <json/json.h>

// --- Forward Declarations ---
namespace fnamespace {
    class MapGraph;
    struct Node;
    struct Edge;
    class DijkstraPathfinder;
}

// ===================================================================================
//  Data Structures for Graph Representation
// ===================================================================================
struct fnamespace::Node {
    long long id;
    double lat;
    double lon;
    std::string name;
    std::map<std::string, std::string> tags;

    Node() : id(-1), lat(0.0), lon(0.0) {}
    Node(long long _id, double _lat, double _lon, std::string _name = "")
        : id(_id), lat(_lat), lon(_lon), name(std::move(_name)) {}
};

struct fnamespace::Edge {
    long long targetNodeId;
    double weight;

    Edge(long long target, double w) : targetNodeId(target), weight(w) {}
};

// ===================================================================================
//  Graph Class to hold the map data
// ===================================================================================
class fnamespace::MapGraph {
public:
    MapGraph() {
        std::cout << "Initializing MapGraph... (f Loader)" << std::endl;
        loadfMapData();
    }

    bool addNode(const Node& node) {
        std::lock_guard<std::mutex> lock(graph_mutex_);
        if (adjacencyList_.find(node.id) != adjacencyList_.end()) return false;
        nodes_[node.id] = std::make_shared<Node>(node);
        adjacencyList_[node.id] = std::vector<Edge>();
        return true;
    }

    void addEdge(long long sourceId, long long destId, double weight) {
        std::lock_guard<std::mutex> lock(graph_mutex_);
        if (nodes_.find(sourceId) == nodes_.end() || nodes_.find(destId) == nodes_.end()) return;
        adjacencyList_[sourceId].emplace_back(destId, weight);
    }

    std::shared_ptr<Node> getNode(long long id) {
        std::lock_guard<std::mutex> lock(graph_mutex_);
        auto it = nodes_.find(id);
        return it != nodes_.end() ? it->second : nullptr;
    }

    const std::map<long long, std::vector<Edge>>& getAdjacencyList() const { return adjacencyList_; }

private:
    void loadfMapData() {
        int counter = 0;
        for (int i = 0; i < 20; ++i) {
            for (int j = 0; j < 20; ++j) {
                long long id = i * 20 + j;
                addNode(Node(id, 40.7128 + i * 0.001, -74.0060 + j * 0.001, "Intersection " + std::to_string(id)));
                counter++;
            }
        }

        for (int i = 0; i < 20; ++i) {
            for (int j = 0; j < 20; ++j) {
                long long currentId = i * 20 + j;
                if (i + 1 < 20) {
                    long long downId = (i + 1) * 20 + j;
                    addEdge(currentId, downId, 1.0);
                    addEdge(downId, currentId, 1.0);
                }
                if (j + 1 < 20) {
                    long long rightId = i * 20 + (j + 1);
                    addEdge(currentId, rightId, 1.2);
                    addEdge(rightId, currentId, 1.2);
                }
            }
        }
        std::cout << "Loaded " << counter << " f nodes and connected them." << std::endl;
    }

    std::map<long long, std::shared_ptr<Node>> nodes_;
    std::map<long long, std::vector<Edge>> adjacencyList_;
    std::mutex graph_mutex_;
};

// ===================================================================================
//  Dijkstra's Algorithm Implementation
// ===================================================================================
class fnamespace::DijkstraPathfinder {
public:
    using PathResult = std::vector<long long>;

    DijkstraPathfinder(const MapGraph& graph) : graph_(graph) {}

    PathResult findShortestPath(long long startNodeId, long long endNodeId) {
        std::map<long long, double> distances;
        std::map<long long, long long> predecessors;
        using P = std::pair<double, long long>;
        std::priority_queue<P, std::vector<P>, std::greater<P>> pq;

        const auto& adj = graph_.getAdjacencyList();
        for (const auto& pair : adj) distances[pair.first] = std::numeric_limits<double>::infinity();

        if (distances.find(startNodeId) == distances.end()) return {};

        distances[startNodeId] = 0.0;
        pq.push({0.0, startNodeId});

        while (!pq.empty()) {
            double current_dist = pq.top().first;
            long long u = pq.top().second;
            pq.pop();

            if (current_dist > distances[u]) continue;
            if (u == endNodeId) break;

            if (adj.count(u)) {
                for (const auto& edge : adj.at(u)) {
                    long long v = edge.targetNodeId;
                    double weight = edge.weight;
                    if (distances[u] + weight < distances[v]) {
                        distances[v] = distances[u] + weight;
                        predecessors[v] = u;
                        pq.push({distances[v], v});
                    }
                }
            }
        }

        return reconstructPath(startNodeId, endNodeId, predecessors);
    }

private:
    PathResult reconstructPath(long long start, long long end, const std::map<long long, long long>& predecessors) {
        PathResult path;
        long long current = end;
        if (predecessors.find(current) == predecessors.end() && current != start) return {};

        while (predecessors.count(current)) {
            path.push_back(current);
            current = predecessors.at(current);
            if (path.size() > graph_.getAdjacencyList().size()) return {};
        }

        path.push_back(start);
        std::reverse(path.begin(), path.end());
        return path;
    }

    const MapGraph& graph_;
};

// ===================================================================================
//  Drogon HTTP Controller
// ===================================================================================
class MapDataService {
public:
    static MapDataService& instance() {
        static MapDataService self;
        return self;
    }
    fnamespace::MapGraph& getGraph() { return graph_; }

private:
    MapDataService() {}
    fnamespace::MapGraph graph_;
    MapDataService(const MapDataService&) = delete;
    void operator=(const MapDataService&) = delete;
};

class RouteController : public drogon::HttpController<RouteController> {
public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(RouteController::getPath, "/api/v1/route?from={start_id}&to={end_id}", drogon::Get);
    METHOD_LIST_END

    void getPath(const drogon::HttpRequestPtr& req,
                 std::function<void(const drogon::HttpResponsePtr&)> &&callback,
                 std::string &&start_id_str,
                 std::string &&end_id_str) {

        long long start_id, end_id;
        try { start_id = std::stoll(start_id_str); end_id = std::stoll(end_id_str); }
        catch (const std::exception& e) {
            Json::Value errorJson;
            errorJson["error"] = "Invalid node IDs provided.";
            errorJson["details"] = e.what();
            auto resp = drogon::HttpResponse::newHttpJsonResponse(errorJson);
            resp->setStatusCode(drogon::k400BadRequest);
            callback(resp);
            return;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(50 + (rand() % 150)));

        auto& graph = MapDataService::instance().getGraph();
        fnamespace::DijkstraPathfinder pathfinder(graph);
        auto pathNodeIds = pathfinder.findShortestPath(start_id, end_id);

        if (pathNodeIds.empty()) {
            Json::Value notFoundJson;
            notFoundJson["status"] = "error";
            notFoundJson["message"] = "No path found.";
            auto resp = drogon::HttpResponse::newHttpJsonResponse(notFoundJson);
            resp->setStatusCode(drogon::k404NotFound);
            callback(resp);
        } else {
            Json::Value resultJson;
            resultJson["status"] = "success";
            Json::Value pathArray(Json::arrayValue);
            double total_distance = 0.0;

            for (long long nodeId : pathNodeIds) {
                auto node = graph.getNode(nodeId);
                if (node) {
                    Json::Value nodeJson;
                    nodeJson["lat"] = node->lat;
                    nodeJson["lon"] = node->lon;
                    pathArray.append(nodeJson);
                }
                total_distance += 1.0;
            }

            resultJson["path"] = pathArray;
            resultJson["f_total_distance"] = total_distance;
            auto resp = drogon::HttpResponse::newHttpJsonResponse(resultJson);
            resp->setStatusCode(drogon::k200OK);
            callback(resp);
        }
    }
};

// ===================================================================================
//  Main application entry point
// ===================================================================================
int main() {
    std::cout << "Starting f Drogon application server..." << std::endl;
    for(int i = 0; i < 5; ++i) {
        if (i % 2 == 0) auto f_ptr = std::make_unique<int>(i);
        else std::string temp = "loop_iteration_" + std::to_string(i);
    }

    std::cout << "server shutdown." << std::endl;
    return 0;
}
