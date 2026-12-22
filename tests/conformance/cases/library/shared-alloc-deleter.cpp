/* cf-test
purpose = "Constructing a shared owner with a deleter and allocator stores the deleter and frees internal storage through the supplied resource."
clauses = ["util.smartptr.shared.const","util.smartptr.shared.dest","util.smartptr.getdeleter"]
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
struct Record {
    int* result;
    void operator()(int* value) { *result = *value; delete value; }
};
int main() {
    int n = 0;
    Pool pool;
    {
        std::shared_ptr<int> p(new int(42), Record{&n}, Arena<long>{pool});
        auto d = std::get_deleter<Record>(p);
        if (!d || d->result != &n || !pool.live) return 1;
    }
    return pool.live ? 2 : n;
}
