/* cf-test
purpose = "Release storage when a constructor invoked by new_object throws."
clauses = ["mem.poly.allocator.mem"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
struct CountResource : std::pmr::memory_resource {
  int live = 0, acquired = 0, released = 0;
  int group;
  explicit CountResource(int g = 0) : group(g) {}
  void *do_allocate(std::size_t n, std::size_t a) override {
    auto x = std::pmr::new_delete_resource()->allocate(n, a);
    ++live;
    ++acquired;
    return x;
  }
  void do_deallocate(void *p, std::size_t n, std::size_t a) override {
    --live;
    ++released;
    std::pmr::new_delete_resource()->deallocate(p, n, a);
  }
  bool do_is_equal(const std::pmr::memory_resource &r) const noexcept override {
    auto q = dynamic_cast<const CountResource *>(&r);
    return q && q->group == group;
  }
};
struct X {
  X(int v) { throw v; }
};
int main() {
  CountResource r;
  p::polymorphic_allocator<int> a(&r);
  try {
    auto x = a.new_object<X>(42);
  } catch (int value) {
    return r.live == 0 && r.released == 1 ? value : 0;
  }
  return 1;
}
