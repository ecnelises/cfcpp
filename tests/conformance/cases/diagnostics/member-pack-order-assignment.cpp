/* cf-test
purpose = "A concrete list cannot stand in for an expansion on the copy assignment operator."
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
  X &operator=(const X &)
    requires All<Ts...>
  {
    n = 1;
    return *this;
  }
  X &operator=(const X &)
    requires Small<int, char>
  {
    n = 42;
    return *this;
  }
};
int main() {
  using Y = X<int, char>;
  Y y;
  Y w;
  y = w; // cf-fail
  return y.n;
}
