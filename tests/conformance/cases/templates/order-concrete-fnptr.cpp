/* cf-test
purpose = "Resolve an alias for a function pointer before comparing parameter patterns."
clauses = ["temp.deduct.partial", "temp.func.order", "dcl.fct"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
using Fn = int (*)(lib::Sink *);
namespace generic {
template <class T> int rank(const T &, Fn) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, int (*)(lib::Sink *)) {
  return 42;
}
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out;
  using generic::rank;
  return rank(a, nullptr);
}
