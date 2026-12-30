/* cf-test
purpose = "Declare a function returning a reference to the array."
clauses = ["dcl.array", "dcl.ref"]
mode = "run"
result = 42
*/
struct S;
S (&get())[2];
int main() { return 42; }
