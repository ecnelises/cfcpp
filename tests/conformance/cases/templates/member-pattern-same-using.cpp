/* cf-test
purpose = "Introduce a namespace tag in a same-spelling alias declaration."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct X {
  using S = struct S;
  S *p;
};
struct S {
  int n;
};
int main() {
  S s{42};
  X<int> x{&s};
  return x.p->n;
}
