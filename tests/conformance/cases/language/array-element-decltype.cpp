/* cf-test
purpose = "Recover an incomplete array type with decltype."
clauses = ["dcl.array", "dcl.type.decltype"]
mode = "run"
result = 42
*/
struct S;
extern S v[2];
using A = decltype(v);
int main() { return 42; }
