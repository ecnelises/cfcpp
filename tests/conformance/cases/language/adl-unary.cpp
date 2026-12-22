/* cf-test
purpose = "Nonmember unary operators can be hidden friends."
clauses = ["basic.lookup.argdep","over.match.oper"]
mode = "run"
result = 42
*/
namespace data {
struct N { int n; friend int operator-(N a) { return -a.n; } };
}
int main() { return -data::N{-42}; }
