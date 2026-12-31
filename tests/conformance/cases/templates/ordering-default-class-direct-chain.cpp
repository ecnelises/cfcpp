/* cf-test
purpose = "Expand successive class defaults referencing earlier parameters."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T> struct Wrap {};
template<class T, class U = Wrap<T>, class V = Wrap<U>> struct Choice {
  static constexpr int value = 0;
};
template<class T, class U> struct Choice<T, U, Wrap<U>> {
  static constexpr int value = 1;
};
template<class T> struct Choice<T> {
  static constexpr int value = 42;
};
int main() { return Choice<int>::value; }
