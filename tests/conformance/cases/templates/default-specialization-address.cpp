/* cf-test
purpose = "Preserve the address of a single specialization."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
struct X {
  int n;
  constexpr X() : n(42) {}
};
template<class T> constexpr T x;
constexpr auto p = &x<X>;
int main() { return p == &x<X> ? p->n : 0; }
