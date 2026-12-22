/* cf-test
purpose = "Scalar and array overwrite factories allow explicit writes to uninitialized elements and release all resources."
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
    int result = 0;
    {
        auto a = std::allocate_shared_for_overwrite<int[]>(Arena<int>{pool}, 3);
        auto b = std::allocate_shared_for_overwrite<int>(Arena<int>{pool});
        a[2] = 20;
        *b = 22;
        result = a[2] + *b;
    }
    return pool.live ? 1 : result;
}
