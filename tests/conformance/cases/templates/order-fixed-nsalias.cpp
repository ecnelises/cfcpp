/* cf-test
purpose = "Compare a namespace alias and the original path by the type they name."
clauses = ["temp.deduct.partial", "temp.func.order", "over.match.best"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
namespace one = lib;
namespace generic {
template <class T> int rank(const T &, one::Sink *) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, lib::Sink *) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out{};
  using generic::rank;
  return rank(a, &out);
}
