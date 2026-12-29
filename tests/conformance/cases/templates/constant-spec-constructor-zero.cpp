/* cf-test
purpose = "An integer zero leaves a converting constructor available for implicit conversion."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "run"
result = 42
*/
struct X {
  explicit(0) X(int) {}
};
void use(X){};
template<class T>
concept C = requires(T t) { use(t); };
int main() { return C<int> ? 42 : 1; }
