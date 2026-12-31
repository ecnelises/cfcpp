/* cf-test
purpose = "Compare decimal and hexadecimal spellings by their converted value."
clauses = ["temp.deduct.partial", "temp.func.order", "temp.arg.nontype", "temp.type"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
template <int N> struct S {};
using A = S<16>;
namespace generic {
template <class T> int rank(const T &, A *) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, S<0x10> *) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out;
  using generic::rank;
  return rank(a, nullptr);
}
