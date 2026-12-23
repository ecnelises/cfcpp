/* cf-test
purpose = "Destroy a partially built container when appending an element throws."
clauses = ["range.utility.conv.to"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_to_container = 202202}
*/
#include <ranges>
#include <vector>
#include <type_traits>
struct C {
  using value_type = int;
  static inline int count = 0;
  C() { ++count; }
  C(C &&) { ++count; }
  ~C() { --count; }
  void push_back(int i) {
    if (i == 2)
      throw 42;
  }
};
int main() {
  int a[] = {1, 2, 3};
  try {
    auto c = std::ranges::to<C>(a);
  } catch (int i) {
    return i - C::count;
  }
  return 0;
}
