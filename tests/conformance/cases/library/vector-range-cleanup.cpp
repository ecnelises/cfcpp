/* cf-test
purpose = "Destroy a partially constructed prefix on conversion failure."
clauses = ["vector.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <vector>
#include <type_traits>
struct X {
  static inline int live = 0;
  int value;
  X(int x) : value(x) {
    if (x < 0)
      throw 1;
    ++live;
  }
  X(const X &x) : value(x.value) { ++live; }
  ~X() { --live; }
};
int main() {
  int a[] = {40, 2, -1};
  try {
    std::vector<X> v(std::from_range, a);
    return 1;
  } catch (int) {
    return X::live == 0 ? 42 : 2;
  }
}
