// cfcpp implementation choices. Portable cases live in tests/conformance.
#include <memory_resource>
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
  CountResource source;
  std::pmr::unsynchronized_pool_resource a(std::pmr::pool_options{3, 129},
                                           &source);
  auto options = a.options();
  if (options.max_blocks_per_chunk != 3 ||
      options.largest_required_pool_block != 256)
    return 1;
  for (int i = 0; i < 7; ++i) {
    auto block = a.allocate(9, 4);
    if (!block || source.acquired != i / 3 + 1)
      return 2;
  }
  a.release();
  if (source.live)
    return 3;
  std::pmr::synchronized_pool_resource b(&source);
  for (int i = 0; i < 200; ++i) {
    auto block = b.allocate(24, 8);
    if (!block)
      return 4;
  }
  // 4, 8, 16, 32, 64, 64, 64.
  if (source.live != 7)
    return 5;
  b.release();
  return source.live ? 6 : 0;
}
