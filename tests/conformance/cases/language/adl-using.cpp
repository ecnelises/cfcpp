/* cf-test
purpose = "A block-scope using-declaration adds a fallback function template without disabling argument-dependent lookup."
clauses = ["basic.lookup.argdep","namespace.udecl"]
mode = "run"
result = 42
*/
namespace generic { template<class T> int read(T) { return 7; } }
namespace data { struct N {}; int read(N) { return 35; } }
int main() { using generic::read; return read(data::N{}) + read(1); }
