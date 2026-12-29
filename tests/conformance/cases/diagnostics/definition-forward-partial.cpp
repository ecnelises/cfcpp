/* cf-test
purpose = "An earlier matching partial declaration must have a definition."
clauses = ["temp.local", "temp.inst", "temp.res", "temp.spec"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X;
template<class T> struct X<T *>;
template<class T> struct X {
  using P = T;
  using A = X<int *>;
  using R = typename A::P; // cf-fail
};
} // namespace N
int main() { return 42; }
