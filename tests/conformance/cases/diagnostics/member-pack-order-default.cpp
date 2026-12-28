/* cf-test
purpose = "An empty list cannot stand in for an expansion on the default constructor."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class... T>
concept All = (... && (sizeof(T) > 0));
template<class... T>
concept Small = All<T...> && (... && (sizeof(T) < 8));
template<class... Ts> struct X {
  int n;
  X()
    requires All<Ts...>
  {
    n = 1;
  }
  X()
    requires Small<>
  {
    n = 42;
  }
};
int main() {
  using Y = X<>;
  return Y().n; // cf-fail
}
