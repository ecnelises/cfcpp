/* cf-test
purpose = "Declare an external const array before the class definition."
clauses = ["dcl.array", "basic.def"]
mode = "run"
result = 42
*/
struct S;
extern const S a[];
int main() { return 42; }
