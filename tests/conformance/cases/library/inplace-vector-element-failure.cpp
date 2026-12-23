/* cf-test
purpose = "Destroy the partial suffix if element construction throws."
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
int live = 0;
struct X {
  int x;
  X(int n) : x(n) {
    if (n == 0)
      throw 3;
    ++live;
  }
  X(const X &o) : x(o.x) { ++live; }
  ~X() { --live; }
};
int main() {
  std::inplace_vector<X, 5> v;
  v.emplace_back(42);
  int a[] = {10, 0, 3};
  try {
    v.append_range(a);
  } catch (int n) {
    return n == 3 && v.size() == 1 && live == 1 ? v[0].x : 1;
  }
  return 2;
}
