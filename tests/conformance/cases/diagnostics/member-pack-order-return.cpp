/* cf-test
purpose = "A concrete list cannot stand in for an expansion on the member with a trailing return type."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class... T>
concept All = (... && (sizeof(T) > 0));
template<class... T>
concept Small = All<T...> && (... && (sizeof(T) < 8));
template<class... Ts> struct X {
  auto f() const -> int
    requires All<Ts...>
  {
    return 1;
  }
  auto f() const -> int
    requires Small<int, char>
  {
    return 42;
  }
};
int main() {
  using Y = X<int, char>;
  Y y;
  return y.f(); // cf-fail
}
