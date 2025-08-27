#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

// ---------------- MODEL ----------------
class CacheLine {
public:
    int address;    // memory address stored
    int lastUsed;   // for LRU (time step)
    int insertedAt; // for FIFO
    bool valid;     // validity bit
    
    CacheLine(int addr = -1, int time = -1, int insertTime = -1) 
        : address(addr), lastUsed(time), insertedAt(insertTime), valid(addr != -1) {}
};

enum Policy { LRU, FIFO, RANDOM };

class Cache {
private:
    int capacity;
    vector<CacheLine> lines;
    Policy policy;
    static bool randomSeeded;

public:
    Cache(int cap, Policy pol) : capacity(cap), policy(pol) {
        lines.reserve(cap); // Reserve space for better performance
        if (!randomSeeded) {
            srand(static_cast<unsigned int>(time(nullptr)));
            randomSeeded = true;
        }
    }

    bool access(int address, int time) {
        // HIT case - search for address in cache
        for (auto &line : lines) {
            if (line.valid && line.address == address) {
                line.lastUsed = time; // update time for LRU
                return true;
            }
        }

        // MISS case - need to insert new line
        if ((int)lines.size() < capacity) {
            // Cache not full - just add new line
            lines.push_back(CacheLine(address, time, time));
        } else {
            // Cache full - need replacement
            replaceVictim(address, time);
        }
        return false;
    }

private:
    void replaceVictim(int address, int time) {
        if (policy == LRU) {
            // Find least recently used line
            auto lru = min_element(lines.begin(), lines.end(),
                [](const CacheLine &a, const CacheLine &b) {
                    return a.lastUsed < b.lastUsed;
                });
            *lru = CacheLine(address, time, time);
        } 
        else if (policy == FIFO) {
            // Find first in (oldest insertion time)
            auto fifo = min_element(lines.begin(), lines.end(),
                [](const CacheLine &a, const CacheLine &b) {
                    return a.insertedAt < b.insertedAt;
                });
            *fifo = CacheLine(address, time, time);
        } 
        else if (policy == RANDOM) {
            // Random replacement
            int victim = rand() % capacity;
            lines[victim] = CacheLine(address, time, time);
        }
    }

public:
    const vector<CacheLine>& getLines() const {
        return lines;
    }

    int getCapacity() const {
        return capacity;
    }

    Policy getPolicy() const {
        return policy;
    }
};

// Static member definition
bool Cache::randomSeeded = false;

// ---------------- VIEW ----------------
class CacheView {
public:
    void showCache(const vector<CacheLine>& lines, int capacity) {
        cout << "Cache: [ ";
        for (const auto &line : lines) {
            if (line.valid) {
                cout << line.address << " ";
            } else {
                cout << "- ";
            }
        }
        // Show empty slots
        for (int i = lines.size(); i < capacity; i++) {
            cout << "- ";
        }
        cout << "]" << endl;
    }

    void showResult(int hits, int misses, Policy policy) {
        cout << "\n========== Simulation Results ==========\n";
        cout << "Replacement Policy: ";
        switch(policy) {
            case LRU: cout << "LRU (Least Recently Used)"; break;
            case FIFO: cout << "FIFO (First In First Out)"; break;
            case RANDOM: cout << "RANDOM"; break;
        }
        cout << endl;
        
        cout << "Total Hits: " << hits << endl;
        cout << "Total Misses: " << misses << endl;
        int total = hits + misses;
        
        if (total > 0) {
            double hitRatio = (double)hits / total;
            double missRatio = (double)misses / total;
            cout << fixed << setprecision(2);
            cout << "Hit Ratio: " << hitRatio * 100 << "%" << endl;
            cout << "Miss Ratio: " << missRatio * 100 << "%" << endl;
        }
        cout << "=======================================\n";
    }

    void showAccessResult(int address, bool hit, int accessNum) {
        cout << "Access #" << accessNum << ": " << address 
             << " -> " << (hit ? "HIT" : "MISS") << endl;
    }
};

// ---------------- CONTROLLER ----------------
class CacheController {
private:
    Cache cache;
    CacheView view;
    int hits, misses, time;

public:
    CacheController(int cap, Policy pol) : cache(cap, pol), hits(0), misses(0), time(0) {}

    void run(const vector<int>& addresses) {
        cout << "\n========== Cache Simulation Started ==========\n";
        
        for (size_t i = 0; i < addresses.size(); i++) {
            int addr = addresses[i];
            time++;
            bool hit = cache.access(addr, time);
            
            if (hit) {
                hits++;
            } else {
                misses++;
            }
            
            view.showAccessResult(addr, hit, i + 1);
            view.showCache(cache.getLines(), cache.getCapacity());
            cout << endl;
        }
        
        view.showResult(hits, misses, cache.getPolicy());
    }
};

// ---------------- INPUT VALIDATION ----------------
bool isValidInput(int value, int min, int max) {
    return value >= min && value <= max;
}

// ---------------- MAIN ----------------
int main() {
    cout << "========== Cache Simulator ==========\n";
    
    int cacheSize;
    do {
        cout << "Enter cache size (1-100): ";
        cin >> cacheSize;
        if (!isValidInput(cacheSize, 1, 100)) {
            cout << "Please enter a valid cache size between 1 and 100.\n";
        }
    } while (!isValidInput(cacheSize, 1, 100));

    int policyChoice;
    do {
        cout << "Choose replacement policy:\n";
        cout << "  0 = LRU (Least Recently Used)\n";
        cout << "  1 = FIFO (First In First Out)\n";
        cout << "  2 = RANDOM\n";
        cout << "Enter choice (0-2): ";
        cin >> policyChoice;
        if (!isValidInput(policyChoice, 0, 2)) {
            cout << "Please enter 0, 1, or 2.\n";
        }
    } while (!isValidInput(policyChoice, 0, 2));
    
    Policy policy = static_cast<Policy>(policyChoice);

    int n;
    do {
        cout << "Enter number of memory accesses (1-1000): ";
        cin >> n;
        if (!isValidInput(n, 1, 1000)) {
            cout << "Please enter a number between 1 and 1000.\n";
        }
    } while (!isValidInput(n, 1, 1000));

    vector<int> addresses(n);
    cout << "Enter " << n << " memory addresses: ";
    for (int i = 0; i < n; i++) {
        cin >> addresses[i];
    }

    CacheController controller(cacheSize, policy);
    controller.run(addresses);

    return 0;
}