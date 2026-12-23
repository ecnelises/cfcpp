/* cf-test
purpose = "Propagate pair constructor arguments through a polymorphic allocator."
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
int main() {
  CountResource r;
  auto a = p::polymorphic_allocator<int>(&r);
  auto v = a.new_object<std::pair<int, int>>(20, 22);
  int x = v->first + v->second;
  a.delete_object(v);
  return r.live ? 1 : x;
}
