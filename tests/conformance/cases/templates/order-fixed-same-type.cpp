/* cf-test
purpose = "Keep repeated deductions consistent even when a particular call makes two distinct patterns coincide."
clauses = ["temp.deduct.partial", "temp.func.order", "over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
namespace lib {
struct Sink {};
} // namespace lib
namespace generic {
template <class T> int rank(const T &, ::lib::Sink *, const T &) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T>
int rank(const Value<T> &, lib::Sink *, const Value<long> &) {
  return 42;
}
} // namespace data
int main() {
  data::Value<long> a;
  lib::Sink out;
  using generic::rank;
  return rank(a, &out, a); // cf-fail
}
