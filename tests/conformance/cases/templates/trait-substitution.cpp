/* cf-test
purpose = "Discard a disabled alias overload and constrain a second overload through a partial specialization"
clauses = ["meta.rel", "meta.trans.ref", "meta.trans.other", "temp.deduct.type", "temp.constr.decl"]
mode = "run"
result = 42
*/
#include <type_traits>
template <class T>
std::enable_if_t<std::is_same_v<std::remove_reference_t<T>, int>, int>
pick(T &&) { return 40; }
template <class T>
  requires std::is_same_v<std::remove_reference_t<T>, const int>
int pick(T &&) { return 2; }
int pick(...) { return 0; }

int main() {
  int i = 0;
  const int j = 0;
  return pick(i) + pick(j) + pick(1u);
}
