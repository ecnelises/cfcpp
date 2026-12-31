/* cf-test
purpose = "A qualified type with a template parameter's spelling must not participate in deduction."
clauses = ["temp.deduct.partial", "temp.func.order", "temp.deduct.type"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
namespace generic {
template <class Sink> int rank(const Sink &, ::lib::Sink *) { return 1; }
} // namespace generic
namespace data {
template <class Sink> struct Value {};
template <class Sink> int rank(const Value<Sink> &, lib::Sink *) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out;
  using generic::rank;
  return rank(a, &out);
}
