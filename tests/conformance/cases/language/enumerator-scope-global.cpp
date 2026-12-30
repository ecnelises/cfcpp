/* cf-test
purpose = "Reach an earlier enumerator through global qualification."
clauses = ["basic.scope.pdecl", "dcl.enum"]
mode = "run"
result = 42
*/
enum E { A = 40, B = ::A + 2 };
int main() { return B; }
