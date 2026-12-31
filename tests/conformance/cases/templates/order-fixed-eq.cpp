/* cf-test
purpose = "Equivalent fixed spellings cannot break a tie between unrelated function templates."
clauses = ["temp.deduct.partial", "temp.func.order", "over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
namespace lib {
struct Sink {};
} // namespace lib
namespace generic {
template <class T> int rank(const T &, ::lib::Sink *) { return 1; }
} // namespace generic
namespace data {
template <class T> struct Value {};
template <class T> int rank(const T &, lib::Sink *) { return 42; }
} // namespace data
int main() {
  data::Value<int> a;
  lib::Sink out;
  using generic::rank;
  return rank(a, &out); // cf-fail
}
