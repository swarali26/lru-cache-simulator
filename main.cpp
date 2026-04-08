#include <iostream>
#include <string>
#include <vector>   // ✅ ADD THIS
#include "lru_cache.hpp"

void runDemo(const std::string& name, int cap,
             std::vector<std::pair<std::string,int>> ops) {
    std::cout << "\n=== " << name << " (capacity=" << cap << ") ===\n";
    LRUCache<int,int> c(cap);
    int hits = 0, misses = 0;

    for (auto& [type, key] : ops) {
        if (type == "get") {
            int v = c.get(key);
            if (v == -1) { misses++; std::cout << "  GET(" << key << ") → MISS\t"; }
            else          { hits++;   std::cout << "  GET(" << key << ") → HIT  val=" << v << "\t"; }
        } else {
            c.put(key, key * 10);
            std::cout << "  PUT(" << key << "," << key*10 << ")\t\t";
        }
        c.printCache();
    }

    int total = hits + misses;
    float hr = total ? (100.f * hits / total) : 0;
    std::cout << "\nHits: " << hits << "  Misses: " << misses
              << "  Hit Rate: " << hr << "%\n";
}

int main() {
    std::cout << "╔══════════════════════════════╗\n";
    std::cout << "║   LRU Cache Simulator v1.0   ║\n";
    std::cout << "╚══════════════════════════════╝\n";

    // Demo 1: Temporal locality — hot keys stay in cache
    runDemo("Temporal Locality", 3, {
        {"put",1},{"put",2},{"put",3},
        {"get",1},{"get",2},{"get",1},
        {"put",4},
        {"get",1},{"get",2},{"get",3}
    });

    // Demo 2: Cache thrashing — cap+1 keys cycle → 0% hit rate
    runDemo("Cache Thrashing", 3, {
        {"put",1},{"put",2},{"put",3},{"put",4},
        {"get",1},{"put",1},{"get",2},{"put",2},
        {"get",3},{"put",3},{"get",4}
    });

    // Demo 3: Sequential scan
    runDemo("Sequential Scan", 4, {
        {"put",1},{"put",2},{"put",3},{"put",4},
        {"get",1},{"get",2},
        {"put",5},{"put",6},
        {"get",1},{"get",3},{"get",5}
    });

    return 0;
}