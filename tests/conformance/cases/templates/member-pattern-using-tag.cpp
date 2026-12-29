/* cf-test
purpose = "Introduce a class in the defining type of a member alias."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct X {
  using Alias = struct S;
  struct S *p;
};
struct S {
  int n;
};
int main() {
  S s{42};
  X<char> a{&s};
  return a.p->n;
}
