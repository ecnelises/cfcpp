/* cf-test
purpose = "A non-type of the same name does not suppress tag introduction."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
int S = 42;
struct A {
  struct S *p;
};
struct S {
  int n;
};
int main() {
  struct S s{S};
  A a{&s};
  return a.p->n;
}
