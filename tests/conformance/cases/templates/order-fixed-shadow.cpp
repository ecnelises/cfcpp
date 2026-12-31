/* cf-test
purpose = "Identically spelled types from different enclosing namespaces stay distinct after null pointer conversions."
clauses = ["temp.deduct.partial", "temp.func.order", "over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
namespace lib {
struct Sink {};
} // namespace lib
namespace generic {
template <class T> int rank(const T &, lib::Sink *) { return 1; }
} // namespace generic
namespace data {
namespace lib {
struct Sink {};
} // namespace lib
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, lib::Sink *) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out;
  using generic::rank;
  return rank(a, nullptr); // cf-fail
}
