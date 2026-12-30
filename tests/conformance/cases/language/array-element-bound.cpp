/* cf-test
purpose = "Declare an external array with a specified bound."
clauses = ["dcl.array", "basic.def"]
mode = "run"
result = 42
*/
struct S;
extern S a[2];
int main() { return 42; }
