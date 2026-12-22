/* cf-test
purpose = "An allocator-rebound control block outlives the object and all allocations are released once the final weak owner is destroyed."
clauses = ["util.smartptr.shared.create","util.smartptr.weak.obs","util.smartptr.shared.dest"]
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
struct Payload {
    int* p;
    explicit Payload(int* q) : p(q) {}
    ~Payload() { *p = 42; }
};
int main() {
    Pool pool;
    int result = 0;
    std::weak_ptr<Payload> weak;
    {
        auto p = std::allocate_shared<Payload>(Arena<long>{pool}, &result);
        weak = p;
        if (!pool.live || !weak.lock()) return 1;
    }
    if (result != 42 || !weak.expired()) return 2;
    weak.reset();
    return pool.live ? 3 : result;
}
