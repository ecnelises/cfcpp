/* cf-test
purpose = "Accept capacity and throw bad_alloc beyond it without altering the vector."
clauses = ["inplace.vector.capacity"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
int main() {
  using V = std::inplace_vector<int, 2>;
  V v;
  V::reserve(2);
  V::shrink_to_fit();
  try {
    V::reserve(3);
  } catch (const std::bad_alloc &) {
    return v.empty() && v.capacity() == 2 ? 42 : 1;
  }
  return 2;
}
