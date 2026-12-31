/* cf-test
purpose = "Order a short class specialization against a pointer pattern."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T, class U = T, class V = U *> struct Choice {
  static constexpr int value = 0;
};
template<class T, class U, class V> struct Choice<T, U, V *> {
  static constexpr int value = 1;
};
template<class T> struct Choice<T> {
  static constexpr int value = 42;
};
int main() { return Choice<int>::value; }
