/* cf-test
purpose = "Resolve concrete type arguments inside matching class specializations."
clauses = ["temp.deduct.partial", "temp.func.order", "over.match.best"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
template <class T> struct D {};
using Other = lib::Sink;
namespace generic {
template <class T> int rank(const T &, D<Other> *) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, D<lib::Sink> *) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  D<lib::Sink> out{};
  using generic::rank;
  return rank(a, &out);
}
