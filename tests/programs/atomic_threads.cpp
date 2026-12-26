#include <atomic>
#include <thread>

std::atomic<int> counter{0};
std::atomic<int> constructions{0};
int build() {
    constructions.fetch_add(1);
    return 1;
}
int step() {
    static int amount = build();
    return amount;
}
void* worker(void*) {
    int amount = step();
    for (int i = 0; i < 50000; ++i)
        counter.fetch_add(amount, std::memory_order_relaxed);
    return nullptr;
}
int main() {
    std::thread threads[8];
    for (int i = 0; i < 8; ++i)
        threads[i] = std::thread(worker, nullptr);
    for (int i = 0; i < 8; ++i)
        threads[i].join();
    return constructions.load() == 1 && counter.load() == 400000 ? 0 : 3;
}
