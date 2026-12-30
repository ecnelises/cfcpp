/* cf-test
purpose = "Measure the pointer to an incomplete array."
clauses = ["dcl.array", "expr.sizeof"]
mode = "run"
result = 42
*/
struct S;
extern S v[2];
auto p = sizeof(&v);
int main() { return 42; }
