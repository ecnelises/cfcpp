/* cf-test
purpose = "One makes a conversion operator unavailable for argument copy-initialization."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "run"
result = 42
*/
struct X {
  explicit(1) operator int() const { return 42; }
};
void use(int) {};
template<class T>
concept C = requires(T t) { use(t); };
int main() { return !C<X> ? 42 : 1; }
