/* cf-test
purpose = "A nonmember binary operator can be found through a class argument."
clauses = ["basic.lookup.argdep","over.match.oper"]
mode = "run"
result = 42
*/
namespace data {
struct N { int n; friend int operator+(N a, int b) { return a.n+b; } };
}
int main() { return data::N{41}+1; }
