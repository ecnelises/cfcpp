/* cf-test
purpose = "Only C++26 compares these logical folds over the same class pack by their component constraints."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.variadic"]
cxx20 = { mode = "diagnose", code = "E.overload.ambiguous" }
cxx23 = { mode = "diagnose", code = "E.overload.ambiguous" }
cxx26 = { mode = "run", result = 42, clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.fold"] }
*/
template<class... T>
concept All = (... && (sizeof(T) > 0));
template<class... Ts> struct X {
  operator int() const
    requires(All<Ts> && ...)
  {
    return 1;
  }
  operator int() const
    requires((All<Ts> && ...) && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int, char>;
  Y y;
  return y; // cf-fail
}
