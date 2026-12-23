/* cf-test
purpose = "Allow equal resources of distinct identities to deallocate for each other."
clauses = ["mem.res.eq","mem.res.private"]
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
  CountResource a(1), b(1), c(2);
  if (a != b || a == c)
    return 1;
  auto x = a.allocate(5, 2);
  b.deallocate(x, 5, 2);
  return a.acquired == 1 && b.released == 1 ? 42 : 1;
}
