/* cf-test
purpose = "Release a partially occupied pool and a later oversized block."
clauses = ["mem.res.pool.mem","mem.res.pool.ctor"]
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
  {
    p::unsynchronized_pool_resource a(&r);
    for (int i = 0; i < 32; ++i) {
      auto ptr = a.allocate(24, 8);
    }
    if (!r.live)
      return 1;
    a.release();
    if (r.live)
      return 2;
    auto z = a.allocate(48000, 128);
  }
  return r.acquired == r.released ? 42 : 3;
}
