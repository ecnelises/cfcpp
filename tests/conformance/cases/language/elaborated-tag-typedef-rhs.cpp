/* cf-test
purpose = "Declare a tag in the type of a member typedef."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct A {
  typedef struct S *P;
};
struct S {
  int n;
};
int main() {
  S s{42};
  A::P p = &s;
  return p->n;
}
