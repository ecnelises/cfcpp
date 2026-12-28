/* cf-test
purpose = "Order the ref-qualified noexcept member by the shared enclosing expansion."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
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
