/* cf-test
purpose = "Copy and move packed storage across distinct polymorphic allocators."
clauses = ["vector.bool"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
#include <utility>
#include <memory_resource>
int main() {
  std::pmr::monotonic_buffer_resource a, b;
  std::pmr::vector<bool> x(65, true, &a);
  std::pmr::vector<bool> y(std::move(x), &b);
  std::pmr::vector<bool> z(y, &a);
  y.flip();
  return z.back() && !y.back() && z.get_allocator().resource() == &a &&
                 y.get_allocator().resource() == &b
             ? 42
             : 1;
}
