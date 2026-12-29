/* cf-test
purpose = "An alias chain preserves the need for a complete type at member lookup."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using A = X<int>;
  using B = A;
  using F = typename B::P; // cf-fail
};
} // namespace N
int main() { return 42; }
