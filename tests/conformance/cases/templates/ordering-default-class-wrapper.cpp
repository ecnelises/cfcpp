/* cf-test
purpose = "Complete defaults within two nested class patterns."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T> struct Wrap {};
template<class T, class U = T, class V = U *> struct Box {};
template<class...> struct Choice {
  static constexpr int value = 0;
};
template<class T, class U, class V> struct Choice<Wrap<Box<T, U, V>>> {
  static constexpr int value = 1;
};
template<class T> struct Choice<Wrap<Box<T>>> {
  static constexpr int value = 42;
};
int main() { return Choice<Wrap<Box<int>>>::value; }
