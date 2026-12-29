/* cf-test
purpose = "A false explicit bool conversion leaves the constructor implicit."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "run"
result = 42
*/
struct Flag {
  constexpr explicit operator bool() const { return false; }
};
struct X {
  explicit(Flag{}) X(int) {}
};
void use(X){};
template<class T>
concept C = requires(T t) { use(t); };
int main() { return C<int> ? 42 : 1; }
