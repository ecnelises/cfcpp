/* cf-test
purpose = "An empty list cannot stand in for an expansion on the ref-qualified noexcept member."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class... T>
concept All = (... && (sizeof(T) > 0));
template<class... T>
concept Small = All<T...> && (... && (sizeof(T) < 8));
template<class... Ts> struct X {
  int f() const & noexcept
    requires All<Ts...>
  {
    return 1;
  }
  int f() const & noexcept
    requires Small<>
  {
    return 42;
  }
};
int main() {
  using Y = X<>;
  Y y;
  return y.f(); // cf-fail
}
