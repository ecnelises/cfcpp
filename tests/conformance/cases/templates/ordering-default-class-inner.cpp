/* cf-test
purpose = "Complete an inner argument list in a class partial specialization."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T, class U = T, class V = U *> struct Box {};
template<class...> struct Choice {
  static constexpr int value = 0;
};
template<class T, class U, class V> struct Choice<Box<T, U, V>> {
  static constexpr int value = 1;
};
template<class T> struct Choice<Box<T>> {
  static constexpr int value = 42;
};
int main() { return Choice<Box<int>>::value; }
