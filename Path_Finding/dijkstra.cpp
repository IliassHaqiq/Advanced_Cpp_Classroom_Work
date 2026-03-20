#include <emscripten.h>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>

struct Node {
    int x, y;
    int distance;
    int prev_x, prev_y;
    
    bool operator>(const Node& other) const {
        return distance > other.distance;
    }
};

extern "C" {
    // Grid dimensions
    static int grid_width = 0;
    static int grid_height = 0;
    static std::vector<std::vector<int>> grid;
    static std::vector<std::vector<int>> distances;
    static std::vector<std::vector<std::pair<int, int>>> predecessors;
    
    EMSCRIPTEN_KEEPALIVE
    void init_grid(int width, int height) {
        grid_width = width;
        grid_height = height;
        grid.assign(height, std::vector<int>(width, 0)); // 0 = walkable, 1 = obstacle
        distances.assign(height, std::vector<int>(width, INT_MAX));
        predecessors.assign(height, std::vector<std::pair<int, int>>(width, {-1, -1}));
    }
    
    EMSCRIPTEN_KEEPALIVE
    void set_cell(int x, int y, int value) {
        if (x >= 0 && x < grid_width && y >= 0 && y < grid_height) {
            grid[y][x] = value;
        }
    }
    
    EMSCRIPTEN_KEEPALIVE
    int get_cell(int x, int y) {
        if (x >= 0 && x < grid_width && y >= 0 && y < grid_height) {
            return grid[y][x];
        }
        return -1;
    }
    
    EMSCRIPTEN_KEEPALIVE
    int* find_path(int start_x, int start_y, int end_x, int end_y) {
        // Reset distances and predecessors
        for (int y = 0; y < grid_height; y++) {
            for (int x = 0; x < grid_width; x++) {
                distances[y][x] = INT_MAX;
                predecessors[y][x] = {-1, -1};
            }
        }
        
        // Check if start or end is an obstacle
        if (grid[start_y][start_x] == 1 || grid[end_y][end_x] == 1) {
            return nullptr;
        }
        
        // Priority queue for Dijkstra's algorithm
        std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq;
        
        distances[start_y][start_x] = 0;
        pq.push({start_x, start_y, 0, -1, -1});
        
        // Directions: up, down, left, right, and diagonals
        int dx[] = {-1, 1, 0, 0, -1, -1, 1, 1};
        int dy[] = {0, 0, -1, 1, -1, 1, -1, 1};
        int costs[] = {1, 1, 1, 1, 1.414, 1.414, 1.414, 1.414}; // Diagonal costs more
        
        while (!pq.empty()) {
            Node current = pq.top();
            pq.pop();
            
            int x = current.x;
            int y = current.y;
            
            // If we reached the destination
            if (x == end_x && y == end_y) {
                break;
            }
            
            // Explore neighbors
            for (int i = 0; i < 8; i++) {
                int nx = x + dx[i];
                int ny = y + dy[i];
                
                // Check bounds
                if (nx < 0 || nx >= grid_width || ny < 0 || ny >= grid_height) {
                    continue;
                }
                
                // Check if it's an obstacle
                if (grid[ny][nx] == 1) {
                    continue;
                }
                
                // Calculate new distance
                int new_distance = distances[y][x] + (int)(costs[i] * 10); // Scale for integer precision
                
                // If we found a shorter path
                if (new_distance < distances[ny][nx]) {
                    distances[ny][nx] = new_distance;
                    predecessors[ny][nx] = {x, y};
                    pq.push({nx, ny, new_distance, x, y});
                }
            }
        }
        
        // Reconstruct path
        if (distances[end_y][end_x] == INT_MAX) {
            return nullptr; // No path found
        }
        
        std::vector<std::pair<int, int>> path;
        int px = end_x;
        int py = end_y;
        
        while (px != -1 && py != -1) {
            path.push_back({px, py});
            if (px == start_x && py == start_y) break;
            int temp_x = predecessors[py][px].first;
            int temp_y = predecessors[py][px].second;
            px = temp_x;
            py = temp_y;
        }
        
        std::reverse(path.begin(), path.end());
        
        // Allocate memory for path (format: [length, x1, y1, x2, y2, ...])
        int* result = (int*)malloc((path.size() * 2 + 1) * sizeof(int));
        result[0] = path.size();
        for (size_t i = 0; i < path.size(); i++) {
            result[i * 2 + 1] = path[i].first;
            result[i * 2 + 2] = path[i].second;
        }
        
        return result;
    }
    
    EMSCRIPTEN_KEEPALIVE
    void free_path(int* path) {
        if (path) {
            free(path);
        }
    }
    
    EMSCRIPTEN_KEEPALIVE
    int get_distance(int x, int y) {
        if (x >= 0 && x < grid_width && y >= 0 && y < grid_height) {
            return distances[y][x] == INT_MAX ? -1 : distances[y][x];
        }
        return -1;
    }
}
