/* cf-test
purpose = "A size query looks through an earlier alias for the incomplete specialization."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using A = X<int>;
  static_assert(sizeof(A) > 0); // cf-fail
};
} // namespace N
int main() { return 42; }
