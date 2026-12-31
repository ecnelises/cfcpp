/* cf-test
purpose = "Select a function template by address when fixed names use different qualifiers."
clauses = ["temp.deduct.partial", "temp.func.order", "over.over"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
namespace data {
template <class T> int rank(const T &, ::lib::Sink *) { return 1; }
} // namespace data
namespace data {
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, lib::Sink *) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out;
  int (*pf)(const data::Value<int> &, lib::Sink *) = data::rank;
  return pf(a, &out);
}
