/* cf-test
purpose = "Reject a call when a concrete alias and a dependent specialization impose competing restrictions."
clauses = ["temp.deduct.partial", "temp.func.order", "over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
namespace lib {
struct Sink {};
} // namespace lib
template <class T> struct Smart {};
using Alias = Smart<int>;
namespace generic {
template <class T> int rank(const T &, Alias *) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, Smart<T> *) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  Smart<int> out{};
  using generic::rank;
  return rank(a, &out); // cf-fail
}
