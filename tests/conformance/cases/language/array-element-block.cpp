/* cf-test
purpose = "Declare external storage with block scope."
clauses = ["dcl.array", "basic.def"]
mode = "run"
result = 42
*/
struct S;
void f() { extern S a[3]; }
int main() { return 42; }
