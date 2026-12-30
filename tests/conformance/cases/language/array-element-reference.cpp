/* cf-test
purpose = "Declare a function taking an array by reference."
clauses = ["dcl.array", "dcl.ref"]
mode = "run"
result = 42
*/
struct S;
void f(S (&)[2]);
int main() { return 42; }
