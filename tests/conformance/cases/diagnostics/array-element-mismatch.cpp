/* cf-test
purpose = "Keep checking the array bound across redeclarations."
clauses = ["basic.types", "dcl.array"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
struct S;
extern S a[2];
struct S {
  int i;
};
S a[3]; // cf-fail
int main() { return 42; }
