/* cf-test
purpose = "A constexpr definition completes a matching const declaration."
clauses = ["temp.decls", "dcl.constexpr"]
mode = "run"
result = 42
*/
template<class T> extern const T v;
template<class U> constexpr U v = 42;
static_assert(v<int> == 42);
int main() { return v<int>; }
