/* cf-test
purpose = "Introduce a namespace tag before a typedef of the same spelling takes effect."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct X {
  typedef struct S S;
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
