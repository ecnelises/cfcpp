/* cf-test
purpose = "Name the array in a typedef."
clauses = ["dcl.array", "dcl.typedef"]
mode = "run"
result = 42
*/
struct S;
typedef S A[3];
int main() { return 42; }
