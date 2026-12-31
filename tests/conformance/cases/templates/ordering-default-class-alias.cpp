/* cf-test
purpose = "Compare a nested alias against the primary template-id."
clauses = ["temp.spec.partial.order", "temp.deduct.partial", "temp.alias"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial", "temp.alias"]
*/
template<class T, class U = T, class V = U *> struct Box {};
template<class T> using Alias = Box<T>;
template<class...> struct Choice {
  static constexpr int value = 0;
};
template<class T, class U, class V> struct Choice<Box<T, U, V>> {
  static constexpr int value = 1;
};
template<class T> struct Choice<Alias<T>> {
  static constexpr int value = 42;
};
int main() { return Choice<Box<int>>::value; }
