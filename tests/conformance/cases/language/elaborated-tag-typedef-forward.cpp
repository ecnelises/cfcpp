/* cf-test
purpose = "A typedef for the class just declared can share its name."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
typedef struct S S;
struct S {
  int n;
};
int main() {
  S s{42};
  return s.n;
}
