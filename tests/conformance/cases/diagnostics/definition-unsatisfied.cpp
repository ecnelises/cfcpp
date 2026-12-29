/* cf-test
purpose = "An unsatisfied requirement on a partial specialization prevents using its definition."
clauses = ["temp.local", "temp.inst", "temp.res", "temp.spec"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X;
template<class T>
  requires(sizeof(T) > 8)
struct X<T *> {
  using P = int;
};
template<class T> struct X {
  using P = T;
  using R = typename X<int *>::P; // cf-fail
};
} // namespace N
int main() { return 42; }
