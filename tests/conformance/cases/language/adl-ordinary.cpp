/* cf-test
purpose = "Lookup merges an ordinary ellipsis candidate and an exact match from the associated namespace."
clauses = ["basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace data { struct N { int v; }; int read(N a) { return a.v; } }
int read(...) { return 0; }
int main() { return read(data::N{42}); }
