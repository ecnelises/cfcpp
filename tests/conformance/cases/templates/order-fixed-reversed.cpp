/* cf-test
purpose = "Match an equivalent fixed type before reaching the deducible argument."
clauses = ["temp.deduct.partial", "temp.func.order", "over.match.best"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
namespace generic {
template <class T> int rank(::lib::Sink *, const T &) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(lib::Sink *, const Value<T> &) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out;
  using generic::rank;
  return rank(&out, a);
}
