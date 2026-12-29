/* cf-test
purpose = "Define a separately declared nested class outside its owner."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct A {
  struct S;
  struct S *p;
};
struct A::S {
  int n;
};
int main() {
  A::S s{42};
  A a{&s};
  return a.p->n;
}
