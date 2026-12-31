/* cf-test
purpose = "Decompose fixed specializations with both type and integer arguments."
clauses = ["temp.deduct.partial", "temp.func.order", "over.match.best"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
template <class T, int N> struct Smart {};
using Alias = Smart<int, 7>;
namespace generic {
template <class T> int rank(const T &, Alias *) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, Smart<int, 7> *) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  Smart<int, 7> out{};
  using generic::rank;
  return rank(a, &out);
}
