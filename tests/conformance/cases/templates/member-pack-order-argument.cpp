/* cf-test
purpose = "Expand a requires-expression inside a function default argument."
clauses = ["temp.variadic", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class... T>
concept Valid = ((sizeof(T) > 0) && ...);
template<class... Ts> struct X {
  static constexpr bool yes() { return true; }
  int f(bool test = yes() && requires(Ts... args) { (args + ...); }) const {
    return test ? 42 : 1;
  }
};
int main() { return X<int, char>{}.f(); }
