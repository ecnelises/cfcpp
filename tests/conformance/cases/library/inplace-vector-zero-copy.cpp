/* cf-test
purpose = "Copy zero capacity containers of a noncopyable element type trivially."
clauses = ["inplace.vector.overview"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
struct X {
  X() = delete;
  X(const X &) = delete;
  ~X() {}
};
using V = std::inplace_vector<X, 0>;
static_assert(std::is_trivially_copyable_v<V>);
static_assert(std::is_trivially_default_constructible_v<V>);
int main() {
  V v;
  V b = v;
  v = b;
  return b.empty() ? 42 : 0;
}
