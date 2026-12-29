/* cf-test
purpose = "Instantiate a template with a tag introduced by the default."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T = struct S> struct X {
  T *p;
};
struct S {
  int n;
};
int main() {
  S s{42};
  X<> x{&s};
  return x.p->n;
}
