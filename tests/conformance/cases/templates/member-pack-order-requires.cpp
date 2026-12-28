/* cf-test
purpose = "Evaluate the parameter pack in a requires-expression used as a trailing constraint."
clauses = ["temp.variadic", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class... T>
concept Valid = ((sizeof(T) > 0) && ...);
template<class... Ts> struct X {
  int f() const
    requires requires(Ts... args) { (args + ...); }
  {
    return 42;
  }
};
int main() { return X<int, char>{}.f(); }
