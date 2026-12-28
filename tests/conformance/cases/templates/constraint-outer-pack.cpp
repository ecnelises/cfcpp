/* cf-test
purpose = "Two occurrences of the enclosing pack are compatible in a member constraint."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class... U>
concept Many = (... && (sizeof(U) > 0));
template<class... Ts> struct X {
  template<class V>
  static int f(V v)
    requires Many<Ts...>
  {
    return 1;
  }
  template<class V>
  static int f(V v)
    requires(Many<Ts...> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int, char>;
  return Y::f(0);
}
