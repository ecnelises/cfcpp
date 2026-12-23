/* cf-test
purpose = "A type pack and a constant pack have independent arities"
clauses = ["temp.deduct.call","temp.variadic"]
mode = "run"
result = 42
hosted = false
*/
template <class... T> struct X {};
template <int... N> struct Y {};
template <class... T, int... N> constexpr int f(X<T...>, Y<N...>) {
  return (sizeof(T) + ... + 0) + (N + ... + 0);
}
int main() { return f(X<char, char>{}, Y<40>{}); }
