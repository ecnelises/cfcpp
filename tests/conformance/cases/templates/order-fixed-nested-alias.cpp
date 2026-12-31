/* cf-test
purpose = "Retain pointer and cv layers on arguments nested in a concrete specialization."
clauses = ["temp.deduct.partial", "temp.func.order", "over.match.best"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
template <class T> struct Smart {};
using Alias = Smart<const lib::Sink *>;
namespace generic {
template <class T> int rank(const T &, Alias *) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, Smart<const lib::Sink *> *) {
  return 42;
}
} // namespace data
int main() {
  data::Value<int> a;
  Smart<const lib::Sink *> out{};
  using generic::rank;
  return rank(a, &out);
}
