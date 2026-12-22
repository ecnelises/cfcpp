/* cf-test
purpose = "A function argument contributes the namespace of its return type."
clauses = ["basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace data { struct N { int n; }; int read(N (*p)(int)) { return p(42).n; } }
data::N make(int v) { return {v}; }
int main() { return read(make); }
