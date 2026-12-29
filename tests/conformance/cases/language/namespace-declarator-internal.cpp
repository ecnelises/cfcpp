/* cf-test
purpose = "Match a prior function with internal linkage."
clauses = ["dcl.meaning", "basic.link"]
mode = "run"
result = 42
*/
namespace A {
static int f(int);
}
int A::f(int n) { return n; }
int main() { return A::f(42); }
