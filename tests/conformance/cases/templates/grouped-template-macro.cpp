/* cf-test
purpose = "Parentheses prevent expansion of a function-like macro while declaring and invoking a function template."
clauses = ["dcl.meaning", "cpp.replace"]
mode = "run"
result = 42
*/
#define max(a, b) bad_macro
template<class T> constexpr T(max)(T a, T b) { return a < b ? b : a; }
static_assert((max)(1, 2) == 2);
int main() { return (max)(40, 42); }
