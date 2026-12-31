/* cf-test
purpose = "Distinct deduced integer types in a fixed specialization prevent a tie break."
clauses = ["temp.deduct.partial", "temp.func.order", "temp.arg.nontype", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
namespace lib {
struct Sink {};
} // namespace lib
template <auto N> struct S {};
using A = S<3>;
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
  return rank(a, nullptr); // cf-fail
}
