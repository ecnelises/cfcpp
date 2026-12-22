#include <atomic>
#include <memory>

using ThreadId = unsigned long;
extern "C" int pthread_create(ThreadId *, const void *, void *(*)(void *), void *);
extern "C" int pthread_join(ThreadId, void **);

struct Payload {
    int value = 42;
    std::atomic<int>* deaths;
    explicit Payload(std::atomic<int>* n) : deaths(n) {}
    ~Payload() { deaths->fetch_add(1); }
};

struct State {
    std::atomic<int> ready{0};
    std::atomic<int> start{0};
    std::atomic<int> errors{0};
    std::weak_ptr<Payload> observer;
};

void* race(void* input) {
    auto& state = *static_cast<State*>(input);
    auto strong = state.observer.lock();
    state.ready.fetch_add(1);
    while (state.start.load() == 0) {}
    if (!strong) state.errors.fetch_add(1);
    for (int i = 0; i < 10000; ++i) {
        auto other = strong;
        auto locked = state.observer.lock();
        if (!locked || other != locked || locked->value != 42)
            state.errors.fetch_add(1);
    }
    strong.reset();
    // Race the final releases. Once promotion fails, the group cannot
    // become live again, even if the object destructor has yet to finish.
    bool expired = false;
    for (int i = 0; i < 10000; ++i) {
        if (auto hold = state.observer.lock()) {
            if (expired || hold->value != 42) state.errors.fetch_add(1);
        } else {
            expired = true;
        }
    }
    return nullptr;
}

int main() {
    std::atomic<int> deaths{0};
    State state;
    auto strong = std::make_shared<Payload>(&deaths);
    state.observer = strong;
    ThreadId threads[8];
    for (int i = 0; i < 8; ++i)
        if (pthread_create(&threads[i], nullptr, race, &state)) return 1;
    while (state.ready.load() != 8) {}
    strong.reset();
    state.start.store(1);
    for (int i = 0; i < 8; ++i)
        if (pthread_join(threads[i], nullptr)) return 2;
    if (!state.observer.expired() || state.observer.lock()) return 3;
    return deaths.load() == 1 && state.errors.load() == 0 ? 0 : 4;
}
