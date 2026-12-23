/* cf-test
purpose = "Deduce a parameter within a class specialization conversion result"
clauses = ["temp.deduct.conv","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct Value {
  T n;
};
struct X {
  template <class T> constexpr operator Value<T>() const { return {T(42)}; }
};
int main() {
  Value<long> v = X{};
  return v.n;
}
