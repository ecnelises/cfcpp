/* cf-test
purpose = "Use a globally qualified enumerator from an unnamed enumeration."
clauses = ["basic.scope.pdecl", "dcl.enum"]
mode = "run"
result = 42
*/
enum { A = 40, B = ::A + 2 };
int main() { return B; }
