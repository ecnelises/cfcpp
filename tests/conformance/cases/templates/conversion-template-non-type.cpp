/* cf-test
purpose = "Deduce both a type and a non-type argument from a class target"
clauses = ["temp.deduct.conv","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
template <class T, int N> struct Item {
  T n;
};
struct X {
  template <class U, int N> operator Item<U, N>() const { return {U(N)}; }
};
int main() {
  Item<int, 42> x = X{};
  return x.n;
}
