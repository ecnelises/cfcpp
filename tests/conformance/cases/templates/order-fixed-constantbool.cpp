/* cf-test
purpose = "Match a fixed Boolean template argument through a class alias."
clauses = ["temp.deduct.partial", "temp.func.order", "over.match.best"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
template <bool N> struct Smart {};
using Alias = Smart<true>;
namespace generic {
template <class T> int rank(const T &, Alias *) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, Smart<true> *) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  Smart<true> out{};
  using generic::rank;
  return rank(a, &out);
}
