/* cf-test
purpose = "Choose the current default resource when copying a vector."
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
#include <vector>
int main() {
  CountResource a(1), b(2);
  auto old = p::set_default_resource(&a);
  int x;
  {
    p::vector<int> v(&b);
    v.push_back(42);
    auto w = v;
    x = w.get_allocator().resource() == &a ? w[0] : 1;
  }
  p::set_default_resource(old);
  return a.live || b.live ? 2 : x;
}
