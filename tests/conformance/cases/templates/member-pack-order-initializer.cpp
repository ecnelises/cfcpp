/* cf-test
purpose = "Expand a requires-expression in a default member initializer."
clauses = ["temp.variadic", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class... T>
concept Valid = ((sizeof(T) > 0) && ...);
template<class... Ts> struct X {
  static constexpr bool yes() { return true; }
  bool test = yes() && requires(Ts... args) { (args + ...); };
  int f() const { return test ? 42 : 1; }
};
int main() { return X<int, char>{}.f(); }
