/* cf-test
purpose = "Form an array alias of a forward-declared class."
clauses = ["dcl.array", "dcl.typedef"]
mode = "run"
result = 42
*/
struct S;
using A = S[3];
int main() { return 42; }
