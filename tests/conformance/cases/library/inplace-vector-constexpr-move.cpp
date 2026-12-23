/* cf-test
purpose = "Move a nontrivial element with a constexpr destructor."
clauses = ["inplace.vector.modifiers"]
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
  int i;
  constexpr X(int v) : i(v) {}
  constexpr X(X &&x) noexcept : i(x.i) { x.i = 0; }
  constexpr X &operator=(X &&x) noexcept {
    i = x.i;
    x.i = 0;
    return *this;
  }
  constexpr ~X() { i = 0; }
};
constexpr int f() {
  std::inplace_vector<X, 2> v;
  v.emplace_back(40);
  v.emplace(v.begin(), 2);
  auto y = std::move(v);
  return y[0].i + y[1].i;
}
static_assert(f() == 42);
int main() { return f(); }
