/* cf-test
purpose = "Use ADL for the common prefix and move construct the excess."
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
int calls;
struct X {
  int a;
  friend void swap(X &x, X &y) noexcept {
    ++calls;
    std::swap(x.a, y.a);
  }
};
int main() {
  std::inplace_vector<X, 4> v, w;
  v.push_back(X{40});
  w.push_back(X{2});
  w.push_back(X{4});
  v.swap(w);
  return calls == 1 && v[1].a == 4 ? v[0].a + w[0].a : 1;
}
