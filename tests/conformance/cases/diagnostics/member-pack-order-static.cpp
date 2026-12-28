/* cf-test
purpose = "A concrete list cannot stand in for an expansion on the static function."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class... T>
concept All = (... && (sizeof(T) > 0));
template<class... T>
concept Small = All<T...> && (... && (sizeof(T) < 8));
template<class... Ts> struct X {
  static int f()
    requires All<Ts...>
  {
    return 1;
  }
  static int f()
    requires Small<int, char>
  {
    return 42;
  }
};
int main() {
  using Y = X<int, char>;
  return Y::f(); // cf-fail
}
