/* cf-test
purpose = "Match integral suffixes through the declared type of an unsigned template argument."
clauses = ["temp.deduct.partial", "temp.func.order", "temp.arg.nontype", "temp.type"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
template <unsigned N> struct S {};
using A = S<3U>;
namespace generic {
template <class T> int rank(const T &, A *) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, S<3u> *) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out;
  using generic::rank;
  return rank(a, nullptr);
}
