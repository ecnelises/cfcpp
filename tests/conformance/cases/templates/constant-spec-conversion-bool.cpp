/* cf-test
purpose = "A true explicit bool conversion makes the conversion operator explicit."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "run"
result = 42
*/
struct Flag {
  constexpr explicit operator bool() const { return true; }
};
struct X {
  explicit(Flag{}) operator int() const { return 42; }
};
void use(int) {};
template<class T>
concept C = requires(T t) { use(t); };
int main() { return !C<X> ? 42 : 1; }
