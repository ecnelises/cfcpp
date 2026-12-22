/* cf-test
purpose = "Hints, size limits, construction, destruction and copy-selection dispatch to the operations supplied by the allocator."
clauses = ["allocator.traits.members","specialized.construct","specialized.destroy"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
struct Hook {
    using value_type = int;
    int calls;
    int* allocate(std::size_t n) { return std::allocator<int>{}.allocate(n); }
    int* allocate(std::size_t n, const void* p) {
        if (p == this) ++calls;
        return allocate(n);
    }
    void deallocate(int* p, std::size_t n) { std::allocator<int>{}.deallocate(p,n); }
    void construct(int* p, int x) { ++calls; std::construct_at(p,x); }
    void destroy(int* p) { ++calls; std::destroy_at(p); }
    std::size_t max_size() const noexcept { return 18; }
    Hook select_on_container_copy_construction() const { return Hook{calls + 1}; }
};
int main() {
    using A = std::allocator_traits<Hook>;
    Hook alloc{0};
    auto p = A::allocate(alloc, 1, &alloc);
    A::construct(alloc, p, 20);
    int n = *p;
    A::destroy(alloc,p);
    A::deallocate(alloc,p,1);
    return n + A::max_size(alloc) + A::select_on_container_copy_construction(alloc).calls;
}
