/* cf-test
purpose = "A specialization associates classes from its type template arguments."
clauses = ["basic.lookup.argdep"]
mode = "run"
result = 42
*/
template<class T> struct Box { T value; };
namespace data { struct N { int n; }; int read(Box<N> a) { return a.value.n; } }
int main() { Box<data::N> b{{42}}; return read(b); }
