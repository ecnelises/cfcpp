/* cf-test
purpose = "An unrelated pointer partial specialization cannot supply a definition."
clauses = ["temp.local", "temp.inst", "temp.res", "temp.spec"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X;
template<class T> struct X<T *> {
  using P = int;
};
template<class T> struct X {
  using P = T;
  using R = typename X<int>::P; // cf-fail
};
} // namespace N
int main() { return 42; }
