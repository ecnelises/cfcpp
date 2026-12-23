/* cf-test
purpose = "Permit assignment to a class prvalue without a ref qualifier"
clauses = ["class.copy.assign","over.match.oper","over.match.best"]
mode = "run"
result = 42
*/
struct S {
  int n;
};
int main() { return (S{0} = S{42}).n; }
