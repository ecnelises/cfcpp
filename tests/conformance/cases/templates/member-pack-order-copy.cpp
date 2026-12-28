/* cf-test
purpose = "Discard an unsatisfied refinement on the copy constructor after substituting the class pack."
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
  X() = default;
  X(const X &)
    requires Small<Ts...>
  {
    n = 1;
  }
  X(const X &)
    requires All<Ts...>
  {
    n = 42;
  }
};
int main() {
  using Y = X<long long>;
  Y y;
  return Y(y).n;
}
