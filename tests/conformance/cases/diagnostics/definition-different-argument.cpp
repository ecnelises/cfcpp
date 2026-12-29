/* cf-test
purpose = "Resolve the aliased argument before selecting a partial specialization."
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
  using A = int;
  using R = typename X<A>::P; // cf-fail
};
} // namespace N
int main() { return 42; }
