/* cf-test
purpose = "An empty list cannot stand in for an expansion on the conversion function."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class... T>
concept All = (... && (sizeof(T) > 0));
template<class... T>
concept Small = All<T...> && (... && (sizeof(T) < 8));
template<class... Ts> struct X {
  operator int() const
    requires All<Ts...>
  {
    return 1;
  }
  operator int() const
    requires Small<>
  {
    return 42;
  }
};
int main() {
  using Y = X<>;
  Y y;
  return y; // cf-fail
}
