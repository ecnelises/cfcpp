/* cf-test
purpose = "Expand a parenthesized trailing condition with a nested requires-expression."
clauses = ["temp.variadic", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class... T>
concept Valid = ((sizeof(T) > 0) && ...);
template<class... Ts> struct X {
  static constexpr bool yes() { return true; }
  int f() const
    requires(yes() && requires(Ts... args) { (args + ...); })
  {
    return 42;
  }
};
int main() { return X<int, char>{}.f(); }
