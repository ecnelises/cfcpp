/* cf-test
purpose = "Compare an unsigned integer alias with a keyword sequence."
clauses = ["temp.deduct.partial", "temp.func.order", "over.match.best"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
using U = unsigned int;
namespace generic {
template <class T> int rank(const T &, U *) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, unsigned *) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  unsigned out{};
  using generic::rank;
  return rank(a, &out);
}
