/* cf-test
purpose = "A forward declaration of the exact specialization cannot supply a member."
clauses = ["temp.local", "temp.inst", "temp.res", "temp.spec"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X;
template<> struct X<int>;
template<class T> struct X {
  using P = T;
  using R = typename X<int>::P; // cf-fail
};
} // namespace N
int main() { return 42; }
