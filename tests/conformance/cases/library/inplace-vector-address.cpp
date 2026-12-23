/* cf-test
purpose = "Use the object address even in the presence of overloaded address-of."
clauses = ["inplace.vector.data"]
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
  X *operator&() { return nullptr; }
  const X *operator&() const { return nullptr; }
};
int main() {
  std::inplace_vector<X, 4> v;
  auto x = v.try_emplace_back(40);
  auto &y = v.push_back(X{2});
  return std::addressof(*x) == v.data() && std::addressof(y) == v.data() + 1
             ? x->i + y.i
             : 1;
}
