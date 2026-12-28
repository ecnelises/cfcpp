/* cf-test
purpose = "A concrete list cannot stand in for an expansion on the converting constructor."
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
  X(int)
    requires All<Ts...>
  {
    n = 1;
  }
  X(int)
    requires Small<int, char>
  {
    n = 42;
  }
};
int main() {
  using Y = X<int, char>;
  return Y(0).n; // cf-fail
}
