/* cf-test
purpose = "Order the converting constructor by the shared enclosing expansion."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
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
    requires Small<Ts...>
  {
    n = 42;
  }
};
int main() {
  using Y = X<int, char>;
  return Y(0).n;
}
