/* cf-test
purpose = "A nested alias designating an unrelated type cannot make one template more specialized."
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
using Writer = lib::Sink;
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, Writer *) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out;
  using generic::rank;
  return rank(a, nullptr); // cf-fail
}
