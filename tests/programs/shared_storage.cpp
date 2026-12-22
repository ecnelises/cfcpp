// Engineering requirement for cfcpp. The single allocation is recommended
// by [util.smartptr.shared.create] and is tracked separately from the matrix.
#include <memory>
#include <cstdint>

struct Stats {
    int allocations = 0;
    int releases = 0;
    int constructions = 0;
    int destructions = 0;
};
template<class T> struct Counting {
    using value_type = T;
    Stats* stats;
    explicit Counting(Stats& s) noexcept : stats(&s) {}
    template<class U> Counting(const Counting<U>& a) noexcept : stats(a.stats) {}
    T* allocate(std::size_t n) {
        ++stats->allocations;
        return std::allocator<T>{}.allocate(n);
    }
    void deallocate(T* p, std::size_t n) noexcept {
        ++stats->releases;
        std::allocator<T>{}.deallocate(p,n);
    }
    template<class U, class... Args> void construct(U* p, Args&&...args) {
        std::construct_at(p, static_cast<Args&&>(args)...);
        ++stats->constructions;
    }
    template<class U> void destroy(U* p) {
        std::destroy_at(p);
        ++stats->destructions;
    }
    template<class U> bool operator==(const Counting<U>& a) const noexcept {
        return stats == a.stats;
    }
};

struct Element {
    alignas(16) int n = 42;
};
int main() {
    Stats stats;
    Counting<Element> alloc(stats);
    std::weak_ptr<Element[]> weak;
    {
        auto p = std::allocate_shared<Element[]>(alloc, 9);
        weak = p;
        if (stats.allocations != 1 || stats.constructions != 9) return 1;
        if (reinterpret_cast<std::uintptr_t>(p.get()) % 16) return 2;
        if (p[8].n != 42) return 3;
    }
    if (!weak.expired() || stats.releases || stats.destructions != 9) return 4;
    weak.reset();
    if (stats.releases != 1) return 5;
    {
        auto p = std::allocate_shared_for_overwrite<Element[]>(alloc, 4);
        if (stats.allocations != 2 || stats.constructions != 9 || p[3].n != 42)
            return 6;
    }
    if (stats.releases != 2 || stats.destructions != 9) return 7;
    {
        auto p = std::allocate_shared<Element>(alloc);
        if (stats.allocations != 3 || stats.constructions != 10 || p->n != 42)
            return 8;
    }
    return stats.releases == 3 && stats.destructions == 10 ? 0 : 9;
}
