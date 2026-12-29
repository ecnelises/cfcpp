/* cf-test
purpose = "Ignore a same-named local declaration in an earlier function."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
void f() {
  struct S;
  struct S *p;
}
struct A {
  struct S *p;
};
S *q;
int main() {
  A a{q};
  return a.p ? 1 : 42;
}
