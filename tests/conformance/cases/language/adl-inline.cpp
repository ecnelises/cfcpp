/* cf-test
purpose = "The enclosing non-inline namespace and its inline namespaces participate in either direction."
clauses = ["basic.lookup.argdep","namespace.def"]
mode = "run"
result = 42
*/
namespace data {
inline namespace v1 { struct N { int n; }; }
int read(N a) { return a.n; }
struct M { int n; };
inline namespace v1 { int read(M a) { return a.n; } }
}
int main() { return read(data::N{24}) + read(data::M{18}); }
