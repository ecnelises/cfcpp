/* cf-test
purpose = "Move assignment with unequal non-propagating allocators moves each unique owner and preserves the destination allocation resource."
clauses = ["container.requirements.general","allocator.traits.types","vector.cons"]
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
    using P = std::unique_ptr<int>;
    using V = std::vector<P, Arena<P>>;
    Pool x, y;
    int result = 0;
    {
        V source{Arena<P>{x}};
        source.push_back(std::make_unique<int>(42));
        auto original = source.front().get();
        V target{Arena<P>{y}};
        target.push_back(std::make_unique<int>(1));
        target = std::move(source);
        if (target.get_allocator().pool != &y) return 1;
        if (target.front().get() != original) return 2;
        result = *target.front();
    }
    return x.live || y.live ? 3 : result;
}
