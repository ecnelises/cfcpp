/* cf-test
purpose = "A fixed specialization must be complete for an alignment query."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  static_assert(alignof(X<int>) > 0); // cf-fail
};
} // namespace N
int main() { return 42; }
