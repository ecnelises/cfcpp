/* cf-test
purpose = "If a shared array element throws, completed elements are destroyed in reverse and the allocator recovers all storage."
clauses = ["util.smartptr.shared.create","except.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <utility>
struct Pool {
    int live = 0;
};
template<class T> struct Arena {
    using value_type = T;
    Pool* pool;
    explicit Arena(Pool& p) noexcept : pool(&p) {}
    template<class U> Arena(const Arena<U>& a) noexcept : pool(a.pool) {}
    T* allocate(std::size_t n) {
        T* p = std::allocator<T>{}.allocate(n);
        ++pool->live;
        return p;
    }
    void deallocate(T* p, std::size_t n) noexcept {
        --pool->live;
        std::allocator<T>{}.deallocate(p,n);
    }
    template<class U> bool operator==(const Arena<U>& a) const noexcept {
        return pool == a.pool;
    }
};
int started = 0;
int order = 0;
struct Entry {
    int id;
    Entry() : id(++started) { if (id == 3) throw 42; }
    ~Entry() { order = 10 * order + id; }
};
int main() {
    Pool pool;
    try {
        auto p = std::allocate_shared<Entry[]>(Arena<Entry>{pool}, 5);
    } catch (int n) {
        if (pool.live || started != 3 || order != 21) return 1;
        return n;
    }
    return 2;
}
