/* cf-test
purpose = "An unscoped enumerator with value one makes a constructor explicit."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "run"
result = 42
*/
enum E { off, on };
struct X {
  explicit(on) X(int) {}
};
void use(X){};
template<class T>
concept C = requires(T t) { use(t); };
int main() { return !C<int> ? 42 : 1; }
