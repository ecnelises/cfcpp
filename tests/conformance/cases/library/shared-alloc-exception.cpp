/* cf-test
purpose = "Throwing object construction leaves no outstanding storage obtained by allocate_shared."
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
struct Entry { Entry() { throw 42; } };
int main() {
    Pool pool;
    try {
        auto p = std::allocate_shared<Entry>(Arena<int>{pool});
    } catch (int n) {
        return pool.live ? 1 : n;
    }
    return 2;
}
