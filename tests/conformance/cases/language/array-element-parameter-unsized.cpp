/* cf-test
purpose = "Adjust an unknown-bound parameter before checking its type."
clauses = ["dcl.array", "dcl.fct"]
mode = "run"
result = 42
*/
struct S;
void f(S a[]);
int main() { return 42; }
