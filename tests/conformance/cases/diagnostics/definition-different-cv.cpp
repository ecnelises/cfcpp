/* cf-test
purpose = "A const specialization does not define an unrelated unqualified type."
clauses = ["temp.local", "temp.inst", "temp.res", "temp.spec"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X;
template<class T> struct X<const T> {
  using P = int;
};
template<class T> struct X {
  using P = T;
  using A = X<float>;
  using R = typename A::P; // cf-fail
};
} // namespace N
int main() { return 42; }
