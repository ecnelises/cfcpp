/* cf-test
purpose = "A chain of aliases can supply a fixed argument."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using A = unsigned long;
  using B = A;
  using F = typename X<B>::P; // cf-fail
};
} // namespace N
int main() { return 42; }
