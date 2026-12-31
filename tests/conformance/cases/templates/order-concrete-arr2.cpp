/* cf-test
purpose = "Keep both bounds in the pattern for an aliased multidimensional array reference."
clauses = ["temp.deduct.partial", "temp.func.order", "dcl.fct"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
using Arr = int[2][3];
int arr[2][3];
namespace generic {
template <class T> int rank(const T &, Arr &) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, int (&)[2][3]) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out;
  using generic::rank;
  return rank(a, arr);
}
