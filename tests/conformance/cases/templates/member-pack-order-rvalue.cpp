/* cf-test
purpose = "Preserve a parenthesized constraint on an rvalue-qualified member."
clauses = ["temp.variadic", "temp.constr.decl"]
mode = "run"
result = 42
*/
template<class... T>
concept Valid = ((sizeof(T) > 0) && ...);
template<class... Ts> struct X {
  int f() &&
    requires(Valid<Ts...>)
  {
    return 42;
  }
};
int main() { return X<int, char>{}.f(); }
