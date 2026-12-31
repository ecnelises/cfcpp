/* cf-test
purpose = "Compare a pointer to a data member with an alias for the same class and member type."
clauses = ["temp.deduct.partial", "temp.func.order", "dcl.mptr"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
using Ptr = int lib::Sink::*;
namespace generic {
template <class T> int rank(const T &, Ptr) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, int lib::Sink::*) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out;
  using generic::rank;
  return rank(a, nullptr);
}
