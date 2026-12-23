/* cf-test
purpose = "Avoid modifying or converting forwarded values during unsuccessful try operations."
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
int tries;
struct X {
  int i;
  X(int i) : i(i) { ++tries; }
  X(X &&o) : i(o.i) {
    o.i = 0;
    ++tries;
  }
};
int main() {
  std::inplace_vector<X, 1> v;
  v.emplace_back(40);
  X x(2);
  if (v.try_push_back(std::move(x)))
    return 1;
  if (v.try_emplace_back(3))
    return 2;
  return tries == 2 ? v[0].i + x.i : 3;
}
