/* cf-test
purpose = "An out-of-class constructor of an explicit specialization uses its injected name."
clauses = ["temp.expl.spec", "class.ctor"]
mode = "run"
result = 42
*/
template<class T> struct Value { T other; };
template<> struct Value<int> { int n; Value(int); };
Value<int>::Value(int x) : n(x) {}
int main() { Value<int> v(42); return v.n; }
