/* cf-test
purpose = "Allocator-extended copy and move constructors and range assignment all preserve the selected allocation resource."
clauses = ["vector.cons","container.requirements.general"]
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
    using V = std::vector<int, Arena<int>>;
    Pool x, y;
    int result = 0;
    {
        V source(3, 7, Arena<int>{x});
        V copy(source, Arena<int>{y});
        V moved(std::move(copy), Arena<int>{x});
        if (moved.get_allocator().pool != &x) return 1;
        int elements[] = {10,11};
        moved.assign(elements, elements + 2);
        for (int v : source) result += v;
        for (int v : moved) result += v;
    }
    return x.live || y.live ? 2 : result;
}
