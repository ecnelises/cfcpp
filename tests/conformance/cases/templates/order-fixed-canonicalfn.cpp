/* cf-test
purpose = "Preserve fixed type identity in nested function pointer parameters."
clauses = ["temp.deduct.partial", "temp.func.order", "over.match.best"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
namespace generic {
template <class T> int rank(const T &, void (*)(::lib::Sink *)) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, void (*)(lib::Sink *)) {
  return 42;
}
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out;
  using generic::rank;
  return rank(a, nullptr);
}
