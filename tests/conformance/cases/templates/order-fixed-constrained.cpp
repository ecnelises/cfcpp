/* cf-test
purpose = "Match corresponding aliased parameters before preferring a constrained template."
clauses = ["temp.deduct.partial", "temp.func.order", "temp.constr.order"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
namespace generic {
template <class T> int rank(const T &, ::lib::Sink *) { return 1; }
} // namespace generic
namespace data {
using Writer = lib::Sink;
template <class T> struct Value {};
template <class T>
int rank(const T &, Writer *)
  requires(sizeof(T) > 0)
{
  return 42;
}
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out;
  using generic::rank;
  return rank(a, &out);
}
