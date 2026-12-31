/* cf-test
purpose = "Retain cv, ref and exception qualifiers in an aliased member function pointer."
clauses = ["temp.deduct.partial", "temp.func.order", "dcl.mptr"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
using Ptr = int (lib::Sink::*)(int) const & noexcept;
namespace generic {
template <class T> int rank(const T &, Ptr) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T>
int rank(const Value<T> &, int (lib::Sink::*)(int) const & noexcept) {
  return 42;
}
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out;
  using generic::rank;
  return rank(a, nullptr);
}
