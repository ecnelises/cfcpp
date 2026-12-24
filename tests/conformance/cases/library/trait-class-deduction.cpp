/* cf-test
purpose = "Deduce original type and dimension from distinct trait class specializations"
clauses = ["temp.deduct.type", "meta.unary.cat", "meta.unary.prop.query"]
mode = "run"
result = 42
*/
#include <type_traits>
template <class T>
  requires std::is_same_v<T, const int *>
int score(std::is_pointer<T>) { return 40; }
template <class T, unsigned I>
int score(std::extent<T, I>) { return std::extent_v<T, I>; }
int score(...) { return 0; }
int main() {
  return score(std::is_pointer<const int *>{}) +
         score(std::is_pointer<double *>{}) +
         score(std::extent<int[][2], 1>{});
}
