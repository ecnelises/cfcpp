/* cf-test
purpose = "Bind a class first declared as a friend to a visible declaration."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct A {
  friend class S;
};
struct B {
  class S *p;
};
class S {
public:
  int n;
};
int main() {
  S s{42};
  B b{&s};
  return b.p->n;
}
