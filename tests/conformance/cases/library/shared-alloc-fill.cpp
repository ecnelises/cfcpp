/* cf-test
purpose = "Bounded and unbounded shared arrays copy the fill value into each element independently."
clauses = ["util.smartptr.shared.create","util.smartptr.shared.obs"]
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
int main() {
    Pool pool;
    int n = 0;
    {
        auto a = std::allocate_shared<int[]>(Arena<int>{pool}, 3, 14);
        auto b = std::allocate_shared<int[3]>(Arena<int>{pool}, 14);
        a[1] = 0;
        b[0] = 1;
        n = a[0] + b[1] + a[2];
    }
    return pool.live ? 1 : n;
}
