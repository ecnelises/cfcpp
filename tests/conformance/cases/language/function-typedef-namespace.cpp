/* cf-test
purpose = "Match a qualified definition to its namespace declaration."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int F(int);
namespace a {
F run;
}
int a::run(int n) { return n; }
int main() { return a::run(42); }
