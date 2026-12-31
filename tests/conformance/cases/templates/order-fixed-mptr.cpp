/* cf-test
purpose = "Compare equivalent qualifications on the owner of a pointer to member."
clauses = ["temp.deduct.partial", "temp.func.order", "over.match.best"]
mode = "run"
result = 42
*/
namespace lib {
struct Sink {};
} // namespace lib
namespace generic {
template <class T> int rank(const T &, int ::lib::Sink::*) { return 1; }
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
