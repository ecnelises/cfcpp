/* cf-test
purpose = "Respect a using-declaration for a fixed parameter in a candidate found by ADL."
clauses = ["temp.deduct.partial", "temp.func.order", "over.match.best"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
namespace generic {
template <class T> int rank(const T &, ::lib::Sink *) { return 1; }
} // namespace generic
namespace data {
using lib::Sink;
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, Sink *) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out;
  using generic::rank;
  return rank(a, &out);
}
