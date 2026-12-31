/* cf-test
purpose = "A fixed qualified template sharing a parameter name stays independent of that parameter."
clauses = ["temp.deduct.partial", "temp.func.order", "temp.deduct.type"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
template <class> struct T {};
} // namespace lib
namespace generic {
template <class T> int rank(const T &, ::lib::T<int> *) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, lib::T<int> *) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  lib::T<int> out;
  using generic::rank;
  return rank(a, &out);
}
