/* cf-test
purpose = "A representable result of operator int is a valid explicit condition."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "run"
result = 42
*/
struct Flag {
  constexpr operator int() const { return 1; }
};
struct X {
  explicit(Flag{}) operator int() const { return 42; }
};
void use(int) {};
template<class T>
concept C = requires(T t) { use(t); };
int main() { return !C<X> ? 42 : 1; }
