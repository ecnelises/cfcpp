/* cf-test
purpose = "A visible non-type name starts an initializer."
clauses = ["dcl.ambig.res", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
constexpr int n = 42;
template<class T> constexpr T value(n);
int main() { return value<int>; }
