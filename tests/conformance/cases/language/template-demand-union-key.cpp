/* cf-test
purpose = "The union class key is available without completing the class."
clauses = ["temp.inst","meta.unary.cat"]
mode = "run"
result = 42
hosted = true
*/
#include <type_traits>
template <class T> union U {
  static_assert(sizeof(T) > 8);
};
static_assert(std::is_union_v<U<int>>);
int main() { return 42; }
