/* cf-test
purpose = "Stop at a namespace function template before an outer variable"
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
const int find = 0;
namespace ns {
template <class T> int find(T n) { return n; }
int f() { return find(42); }
} // namespace ns
int main() { return ns::f(); }
