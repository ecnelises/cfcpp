/* cf-test
purpose = "Deduce only the first argument and convert the second through type_identity_t"
clauses = ["meta.trans.other", "temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
#include <type_traits>
template <class T> T add(T left, std::type_identity_t<T> right) {
  return left + right;
}
int main() { return add(40, 2u); }
