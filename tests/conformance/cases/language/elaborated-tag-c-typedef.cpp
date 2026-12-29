/* cf-test
purpose = "Complete the class and redeclare its name with a typedef."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
typedef struct S {
  int n;
} S;
struct S *p;
int main() {
  S s{42};
  p = &s;
  return p->n;
}
