/* cf-test
purpose = "Keep the bound when an array alias is used through a reference."
clauses = ["temp.deduct.partial", "temp.func.order", "dcl.fct"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
using Arr = int[3];
int arr[3];
namespace generic {
template <class T> int rank(const T &, Arr &) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, int (&)[3]) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out;
  using generic::rank;
  return rank(a, arr);
}
