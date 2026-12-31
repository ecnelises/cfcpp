/* cf-test
purpose = "Convert a character literal in the declared type of a constant template argument."
clauses = ["temp.deduct.partial", "temp.func.order", "temp.arg.nontype", "temp.type"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
template <char N> struct S {};
using A = S<'A'>;
namespace generic {
template <class T> int rank(const T &, A *) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, S<'A'> *) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out;
  using generic::rank;
  return rank(a, nullptr);
}
