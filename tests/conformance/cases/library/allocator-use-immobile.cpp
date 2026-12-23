/* cf-test
purpose = "Directly construct a noncopyable, nonmovable result."
clauses = ["allocator.uses.construction"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <tuple>
#include <utility>
using A = std::allocator<int>;
struct X {
  using allocator_type = A;
  int n;
  X(int n, const A &) : n(n) {}
  X(X &&) = delete;
  X(const X &) = delete;
};
int main() {
  auto t = std::make_obj_using_allocator<X>(A{}, 42);
  return t.n;
}
