/* cf-test
purpose = "A declaration visible at definition remains visible after a later variable definition"
clauses = ["temp.res", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace N {
extern int n;
template<class T> int f() { return n; }
int n = 42;
}
int main() { return N::f<void>(); }
