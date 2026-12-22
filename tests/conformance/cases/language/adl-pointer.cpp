/* cf-test
purpose = "A pointer argument contributes the entities associated with its pointee."
clauses = ["basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace data { struct N { int n; }; int read(N* p) { return p->n; } }
int main() { data::N a{42}; return read(&a); }
