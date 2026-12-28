/* cf-test
purpose = "Fold over the types of a named function parameter pack in a trailing constraint."
clauses = ["temp.variadic", "temp.constr.decl"]
mode = "run"
result = 42
*/
template<class... T>
concept Valid = ((sizeof(T) > 0) && ...);
template<class... Ts> struct X {
  int f(Ts... args) const
    requires(Valid<decltype(args)> && ...)
  {
    return 42;
  }
};
int main() { return X<int, char>{}.f(0, 'a'); }
