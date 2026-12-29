/* cf-test
purpose = "Complete a class declared with the other non-union key."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
class S;
struct S {
  int n;
};
int main() { return S{42}.n; }
