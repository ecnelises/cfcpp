/* cf-test
purpose = "Look up the element of a list-initializer in the variable namespace."
clauses = ["basic.scope.namespace"]
mode = "run"
result = 42
*/
namespace N {
constexpr int x = 42;
extern int y;
} // namespace N
int N::y{x};
int main() { return N::y; }
