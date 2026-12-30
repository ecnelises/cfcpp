/* cf-test
purpose = "A prior runtime use permits constant evaluation after the constexpr definition."
clauses = ["temp.inst", "dcl.constexpr"]
mode = "run"
result = 42
*/
template<class T> extern const T v;
int f() { return v<int>; }
template<class U> constexpr U v = 42;
static_assert(v<int> == 42);
int main() { return f(); }
