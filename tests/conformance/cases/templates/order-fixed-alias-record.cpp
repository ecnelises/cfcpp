/* cf-test
purpose = "Decompose a concrete class alias before comparing it with a written specialization."
clauses = ["temp.deduct.partial", "temp.func.order", "over.match.best"]
mode = "run"
result = 42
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
template <class T> int rank(const Value<T> &, Smart<int> *) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  Smart<int> out{};
  using generic::rank;
  return rank(a, &out);
}
