/* cf-test
purpose = "Construct only the prefix and destroy exactly the remaining elements."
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
int n;
struct X {
  int k;
  X() = delete;
  X(int k) : k(k) { ++n; }
  ~X() { --n; }
};
int main() {
  {
    std::inplace_vector<X, 3> v;
    v.emplace_back(7);
    v.emplace_back(42);
    if (n != 2 || v.back().k != 42)
      return 1;
    v.pop_back();
    if (n != 1)
      return 2;
  }
  return n == 0 ? 42 : 3;
}
