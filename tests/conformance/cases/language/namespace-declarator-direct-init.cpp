/* cf-test
purpose = "Resolve a call in a parenthesized initializer."
clauses = ["basic.scope.namespace"]
mode = "run"
result = 42
*/
namespace N {
int g() { return 42; }
extern int y;
} // namespace N
int N::y(g());
int main() { return N::y; }
