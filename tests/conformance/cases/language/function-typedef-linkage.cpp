/* cf-test
purpose = "Match a definition to a declaration inside a C linkage specification."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
extern "C" {
typedef int F(int);
F plus;
}
int plus(int x) { return x + 2; }
int main() { return plus(40); }
