/* cf-test
purpose = "Distinct folded integer arguments do not confer a partial ordering."
clauses = ["temp.deduct.partial", "temp.func.order", "temp.arg.nontype", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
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
template <class T> int rank(const Value<T> &, S<2 + 2> *) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out;
  using generic::rank;
  return rank(a, nullptr); // cf-fail
}
