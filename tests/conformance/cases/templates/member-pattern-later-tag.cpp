/* cf-test
purpose = "Keep the earlier namespace binding when a later member hides its name."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S *p;
  struct S {};
};
struct S {
  int n;
};
int main() {
  S s{42};
  X<int> a{&s};
  return a.p->n;
}
