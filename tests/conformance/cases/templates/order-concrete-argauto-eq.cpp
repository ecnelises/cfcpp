/* cf-test
purpose = "Match the type and value of a deduced unsigned argument across an alias."
clauses = ["temp.deduct.partial", "temp.func.order", "temp.arg.nontype", "temp.type"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
template <auto N> struct S {};
using A = S<3u>;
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
