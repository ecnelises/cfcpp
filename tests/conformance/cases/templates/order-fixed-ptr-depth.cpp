/* cf-test
purpose = "Keep intermediate pointer qualifications on an alias in a fixed parameter."
clauses = ["temp.deduct.partial", "temp.func.order", "over.match.best"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
using Alias = lib::Sink *;
namespace generic {
template <class T> int rank(const T &, const Alias *) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, lib::Sink *const *) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink *out{};
  using generic::rank;
  return rank(a, &out);
}
