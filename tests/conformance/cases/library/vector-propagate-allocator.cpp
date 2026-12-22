/* cf-test
purpose = "Copy and move assignments replace a propagating allocator after disposing of any storage obtained from the previous allocator."
clauses = ["vector.cons","container.requirements.general","allocator.traits.types"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <vector>
#include <utility>
struct Pool {
    int live = 0;
};
template<class T> struct Arena {
    using propagate_on_container_copy_assignment = std::true_type;
    using propagate_on_container_move_assignment = std::true_type;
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
    using V = std::vector<int, Arena<int>>;
    Pool x, y;
    int result = 0;
    {
        V source(2,21,Arena<int>{x});
        V copy(1,1,Arena<int>{y});
        copy = source;
        if (copy.get_allocator().pool != &x) return 1;
        V target(1,2,Arena<int>{y});
        auto original = copy.data();
        target = std::move(copy);
        if (target.get_allocator().pool != &x || target.data() != original) return 2;
        result = target[0] + target[1];
    }
    return x.live || y.live ? 3 : result;
}
