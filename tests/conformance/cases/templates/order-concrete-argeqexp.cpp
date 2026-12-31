/* cf-test
purpose = "Fold a fixed expression before comparing the argument of a concrete template alias."
clauses = ["temp.deduct.partial", "temp.func.order", "temp.arg.nontype", "temp.type"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
template <int N> struct S {};
using A = S<3>;
namespace generic {
template <class T> int rank(const T &, A *) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, S<1 + 2> *) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out;
  using generic::rank;
  return rank(a, nullptr);
}
