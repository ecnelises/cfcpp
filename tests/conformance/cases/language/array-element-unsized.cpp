/* cf-test
purpose = "Form an array alias with an unspecified outer bound."
clauses = ["dcl.array", "dcl.typedef"]
mode = "run"
result = 42
*/
struct S;
using A = S[];
int main() { return 42; }
