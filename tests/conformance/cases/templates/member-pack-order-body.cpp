/* cf-test
purpose = "Expand requirement parameters after a call and logical operator in a member body."
clauses = ["temp.variadic", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class... T>
concept Valid = ((sizeof(T) > 0) && ...);
template<class... Ts> struct X {
  static constexpr bool yes() { return true; }
  int f() const {
    return yes() &&
      requires(Ts... args)
    {
      (args + ...);
    }
    ? 42 : 1;
  }
};
int main() { return X<int, char>{}.f(); }
