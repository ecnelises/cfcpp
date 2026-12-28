/* cf-test
purpose = "Discard an unsatisfied refinement on the conversion function after substituting the class pack."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class... T>
concept All = (... && (sizeof(T) > 0));
template<class... T>
concept Small = All<T...> && (... && (sizeof(T) < 8));
template<class... Ts> struct X {
  operator int() const
    requires Small<Ts...>
  {
    return 1;
  }
  operator int() const
    requires All<Ts...>
  {
    return 42;
  }
};
int main() {
  using Y = X<long long>;
  Y y;
  return y;
}
