#include <atomic>
using thread_t = unsigned long;
extern "C" int pthread_create(thread_t*, const void*, void* (*)(void*), void*);
extern "C" int pthread_join(thread_t, void**);
std::atomic<int> counter{0};
void* worker(void*) {
    for (int i = 0; i < 50000; ++i)
        counter.fetch_add(1, std::memory_order_relaxed);
    return nullptr;
}
int main() {
    thread_t threads[8];
    for (int i = 0; i < 8; ++i)
        if (pthread_create(&threads[i], nullptr, worker, nullptr)) return 1;
    for (int i = 0; i < 8; ++i)
        if (pthread_join(threads[i], nullptr)) return 2;
    return counter.load() == 400000 ? 0 : 3;
}
