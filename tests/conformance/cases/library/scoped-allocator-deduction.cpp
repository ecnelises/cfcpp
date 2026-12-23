/* cf-test
purpose = "Deduce all allocator types from the constructor arguments."
clauses = ["allocator.adaptor","over.match.class.deduct"]
mode = "run"
result = 42
hosted = true
*/
#include <scoped_allocator>
#include <memory>
int main() {
  std::scoped_allocator_adaptor s(std::allocator<int>{},
                                  std::allocator<long>{});
  using S =
      std::scoped_allocator_adaptor<std::allocator<int>, std::allocator<long>>;
  static_assert(std::is_same_v<decltype(s), S>);
  return 42;
}
