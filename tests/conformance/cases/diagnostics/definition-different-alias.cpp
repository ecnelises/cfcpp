/* cf-test
purpose = "An alias still needs the specialization it actually denotes."
clauses = ["temp.local", "temp.inst", "temp.res", "temp.spec"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X;
template<> struct X<float> {
  using P = int;
};
template<class T> struct X {
  using P = T;
  using A = X<int>;
  using R = typename A::P; // cf-fail
};
} // namespace N
int main() { return 42; }
