/* cf-test
purpose = "A class-key in a member type can introduce a class with public data."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct A {
  class S *p;
};
class S {
public:
  int n;
};
int main() {
  S s{42};
  A a{&s};
  return a.p->n;
}
