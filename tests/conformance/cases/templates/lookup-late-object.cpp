/* cf-test
purpose = "An ordinary namespace variable first declared after a template definition cannot hide the original binding"
clauses = ["temp.res", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
int n = 42;
namespace N {
template<class T> int value(T) { return n; }
int n = 0;
}
int main() { return N::value(0); }
