/* cf-test
purpose = "Order the member with a trailing return type by the shared enclosing expansion."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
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
    requires Small<Ts...>
  {
    return 42;
  }
};
int main() {
  using Y = X<int, char>;
  Y y;
  return y.f();
}
