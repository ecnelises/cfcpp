/* cf-test
purpose = "Collapse a reference through a fixed alias when ordering two candidates."
clauses = ["temp.deduct.partial", "temp.func.order", "over.match.best"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
using Alias = lib::Sink &;
namespace generic {
template <class T> int rank(const T &, Alias &&) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(const Value<T> &, lib::Sink &) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out{};
  using generic::rank;
  return rank(a, out);
}
