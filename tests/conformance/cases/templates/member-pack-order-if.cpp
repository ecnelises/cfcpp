/* cf-test
purpose = "Expand the parameter list of a requires-expression inside an if constexpr condition."
clauses = ["temp.variadic", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class... T>
concept Valid = ((sizeof(T) > 0) && ...);
template<class... Ts> struct X {
  static constexpr bool yes() { return true; }
  int f() const {
    if constexpr (yes() && requires(Ts... args) { (args + ...); })
      return 42;
    else
      return 1;
  }
};
int main() { return X<int, char>{}.f(); }
