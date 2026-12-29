/* cf-test
purpose = "Declare the namespace class even if the derived template is never instantiated."
clauses = ["class.member.lookup"]
mode = "run"
result = 42
*/
template<class T> struct A : T {
  struct S *s;
};
S *p;
int main() { return p ? 1 : 42; }
