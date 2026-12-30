/* cf-test
purpose = "Require a complete class when defining the array."
clauses = ["dcl.array", "basic.def"]
mode = "diagnose"
code = "E.sema"
*/
struct S;
S a[2]; // cf-fail
int main() { return 42; }
