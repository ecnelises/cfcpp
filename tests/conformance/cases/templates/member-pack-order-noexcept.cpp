/* cf-test
purpose = "Expand the exception condition separately from the trailing requires-clause."
clauses = ["temp.variadic", "temp.constr.decl"]
mode = "run"
result = 42
*/
template<class... T>
concept Valid = ((sizeof(T) > 0) && ...);
template<class... Ts> struct X {
  int f() const noexcept(Valid<Ts...>)
    requires Valid<Ts...>
  {
    return 42;
  }
};
int main() { return X<int, char>{}.f(); }
