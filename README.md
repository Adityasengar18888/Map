# Shortest Path Finder (Road Routing)

**Author:** Aditya Sengar (project)

**Date:** 2025-11-23

---

## Abstract

This report documents the design, implementation, and evaluation of a Shortest Path Finder for road routing. The system uses a C++ backend (Drogon web framework) for graph representation and shortest-path calculations, while the frontend uses HTML, CSS, and JavaScript for interactive map-based visualization. The development environment leverages vcpkg for dependency management and Docker for reproducible builds and deployment. This document explains architecture, algorithms (Dijkstra), data handling, UI, performance results, testing, and future work.

---

## 1. Introduction

Road routing and path-finding systems are foundational components in navigation, logistics, and transportation applications. This project implements a complete prototype that accepts start and end locations on a map, computes a realistic (road-based) shortest path, and displays the route on a web GUI. Key goals were correctness of routing, responsiveness of the UI, reproducible builds, and maintainable modular code.

### 1.1 Scope

* Compute shortest paths on a graph derived from road network nodes and edges.
* Provide an interactive map UI allowing users to set start/end points and view route distance and estimated duration.
* Expose a REST API served by a C++ backend (Drogon) which performs calculation and returns route geometry.
* Containerize the service for consistent deployment using Docker and manage C++ libraries via vcpkg.

---

## 2. System Architecture

### 2.1 High-level components

* **Frontend (HTML/CSS/JS)**: Map rendering using Leaflet, UI controls (set start, set end, compute route), and AJAX calls to backend API.
* **Backend (C++ / Drogon)**: HTTP API endpoints to receive routing requests, run graph algorithms, and respond with JSON containing route coordinates, distance, and duration.
* **Graph Data**: Road network stored in custom JSON/serialized format (nodes with coordinates, adjacency lists with weights) under `project/drogon/json`.
* **Build & Deployment**: vcpkg for libraries, CMake for build orchestration, Docker to produce images for running the service.

### 2.2 Directory Layout (selected)

```
project/
  ├─ drogon/
  │   ├─ json/         # road network data
  │   ├─ dijkstra_drogon.cpp
  │   ├─ HttpController* .h
  │   ├─ main.cpp
  │   └─ index.html, script.js, style.css (frontend assets)
  ├─ src/
  │   └─ main.cc
  ├─ CMakeLists.txt
  ├─ Dockerfile
  └─ vcpkg.json
```

(See project screenshot in repository for exact layout.)

---

## 3. Data Model and Preprocessing

### 3.1 Road Graph Representation

* **Nodes**: unique IDs with latitude/longitude coordinates.
* **Edges**: adjacency representation; each edge stores: `to_node_id`, `distance_meters`, `speed_limit_kmh` (optional), and `one_way` flag.
* **Weighting**: weights for Dijkstra are based on distance or estimated travel time (distance / speed). The system supports both modes; travel-time weighting yields duration-optimal routes.

### 3.2 Data Ingestion

* Raw road network data (OpenStreetMap extracts or preprocessed JSON) is parsed into the internal adjacency format at application startup or preprocessed into a binary/JSON cache for faster load.
* Preprocessing steps included removing isolated nodes, merging very short edges, and optional contraction heuristics for performance (not fully implemented in this prototype).

---

## 4. Algorithms and Implementation

### 4.1 Shortest Path Algorithm

* **Dijkstra's Algorithm** was implemented in C++ as the primary path-finding method. The implementation uses a min-priority queue (binary heap / `std::priority_queue` with negative costs or custom comparator) and adjacency lists for efficiency.

Key implementation notes:

* Distances stored as `double` (meters) and times as `double` (seconds / minutes) where appropriate.
* Parent vector to reconstruct the shortest path once destination is settled.
* Early termination when destination popped from the queue to reduce search space.
* Memory-efficient representations (vectors and unordered_maps) to fit city-sized graphs.

### 4.2 Complexity

* Time complexity: `O((V + E) log V)` for the heap-based Dijkstra; with typical road graphs (sparse) this performs well for single-source queries inside a city.
* Space complexity: `O(V + E)`.

### 4.3 Backend API

* Implemented using the **Drogon** framework to expose a REST endpoint (e.g., `/api/route`) accepting JSON payload:

```json
{ "start": {"lat": ..., "lng": ...}, "end": {"lat": ..., "lng": ...}, "mode": "distance|time" }
```

* The backend finds the nearest graph nodes to the input coordinates (nearest-node mapping using a simple KD-tree or linear search for the prototype), runs Dijkstra, and returns a JSON with:

  * `path`: ordered list of [lat, lng]
  * `distance_meters`
  * `duration_minutes`

---

## 5. Frontend (HTML / CSS / JavaScript)

### 5.1 UI Design Goals

* Clean, minimal header and controls (Set Start, Set End, Find Shortest Route, Clear).
* Map visualization using Leaflet for tile rendering and interactive markers.
* Display of route polyline in a distinct color (red) and distance/duration summary.

### 5.2 Interaction Flow

1. User clicks **Set Start** and places the marker on the map.
2. User clicks **Set End** and places the destination marker.
3. User clicks **Find Shortest Route** -> frontend sends the request to backend API.
4. Backend responds with route geometry -> frontend draws polyline and updates stats.

### 5.3 Notable JS functions (outline)

* `setStart()` / `setEnd()` — put interactive markers and store lat/lng.
* `fetchRoute(start, end, mode)` — `fetch` POST to backend, parse response, draw polyline.
* `drawRoute(coordsArray)` — convert to Leaflet `L.polyline` and add to map.

---

## 6. Build, Packaging, and Deployment

### 6.1 vcpkg for Dependency Management

* The project uses vcpkg to manage C++ dependencies (Drogon and its transitive dependencies). The `vcpkg.json` file lists required packages and is used by CMake toolchain to integrate vcpkg-built libraries.

Advantages:

* Reproducible versions.
* Simplifies cross-platform builds.

### 6.2 CMake

* `CMakeLists.txt` defines targets for the server binary and packaging rules.
* vcpkg toolchain file is passed to CMake for dependency discovery.

### 6.3 Docker

* Dockerfile builds the C++ app using a multi-stage build: build stage uses an image with CMake and vcpkg, final stage contains only runtime artifacts.
* The container serves static frontend assets from a public directory and runs the Drogon server for API endpoints.

Example structure in Dockerfile:

```dockerfile
FROM build-image AS builder
# install vcpkg, build

FROM debian:bookworm-slim
COPY --from=builder /app/bin/server /usr/local/bin/server
EXPOSE 8080
CMD ["/usr/local/bin/server"]
```

---

## 7. Testing and Evaluation

### 7.1 Unit and Integration Testing

* **Unit tests** cover core graph algorithms: small synthetic graphs with known shortest paths.
* **Integration tests** exercise the end-to-end flow: start marker -> backend -> route -> frontend render.

### 7.2 Performance Testing

* Measured computation time for city-scale queries using a representative graph (~tens to hundreds of thousands of nodes depending on dataset size).
* For mid-size graphs typical Dijkstra runtime per query ranged from tens of milliseconds to a few seconds depending on search radius and graph sparsity.
* Memory usage is proportional to graph size; optimization opportunities include compressing node IDs and using succinct data structures.

### 7.3 Example Result

* A representative route (Saket to Noida Sector 62) shown in the prototype returned:

  * Distance: **26.73 km**
  * Duration: **~30.7 min** (using speed-based weighting)

These numbers demonstrate reasonably realistic routing estimates for urban travel, comparable to typical mapping services for similar conditions (no traffic modeling).

---

## 8. Limitations and Future Work

### 8.1 Current Limitations

* **No traffic model**: the routing uses static edge weights; it does not incorporate live or historical traffic.
* **Simplified nearest-node mapping**: a linear or basic KD-tree search can be slow for very large graphs.
* **No advanced routing heuristics**: Contraction Hierarchies or A* with a geographic heuristic could accelerate queries greatly.
* **Turn restrictions and lane-level detail**: not modeled in the current edge representation.

### 8.2 Recommended Improvements

* Implement A* with a heuristic (Haversine distance / estimated time) to reduce explored nodes for long routes.
* Add Contraction Hierarchies (CH) or Transit Node Routing for near-constant time queries on large graphs.
* Integrate traffic data (real-time or time-of-day profiles) to compute travel-time-optimal routes.
* Use an R-tree or optimized spatial index (libspatialindex, S2) for faster nearest-node lookup.
* Add caching for frequent origin-destination pairs and incremental route updates.

---

## 9. Security and Operational Considerations

* **Input validation**: sanitize coordinates before nearest-node lookup to prevent malformed requests.
* **Rate limiting and authentication**: protect the API if exposed publicly.
* **Monitoring**: container metrics, logs, and health checks should be added for production use.

---

## 10. Conclusion

This project demonstrates a full-stack shortest path routing system combining a performant C++ backend with an interactive web frontend. By leveraging Drogon, vcpkg, and Docker, the project achieves a clean separation of concerns, reproducible builds, and portable deployment. The implementation is suitable as a prototype or teaching tool and provides a foundation for production improvements (heuristic search, traffic-aware weights, and advanced spatial indices).

---

## Appendix A — Key Code Snippets

### Dijkstra core (pseudocode / C++ style)

```cpp
vector<double> dist(V, INF);
vector<int> parent(V, -1);
using P = pair<double,int>;
priority_queue<P, vector<P>, greater<P>> pq;

dist[src] = 0; pq.push({0, src});
while (!pq.empty()){
  auto [d,u] = pq.top(); pq.pop();
  if (d>dist[u]) continue;
  if (u==target) break; // early exit
  for (auto &e: adj[u]){
    int v = e.to; double w = e.weight;
    if (dist[v] > d + w){
      dist[v] = d + w; parent[v] = u; pq.push({dist[v], v});
    }
  }
}
// reconstruct path via parent[]
```

---

## Appendix B — How to Build & Run

1. **Clone repository** and ensure vcpkg is installed.
2. `./vcpkg/bootstrap-vcpkg.sh` (if not already done) and install dependencies listed in `vcpkg.json`.
3. `cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake`
4. `cmake --build build --config Release`
5. **Docker**: `docker build -t shortest-path-app .` then `docker run -p 8080:8080 shortest-path-app`.

---

## References

* Dijkstra, E. W. (1959). A note on two problems in connexion with graphs.
* Drogon web framework documentation.
* Leaflet.js documentation.
* vcpkg and CMake documentation.
