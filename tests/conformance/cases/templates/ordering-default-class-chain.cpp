/* cf-test
purpose = "Follow chained wrappers while ordering class specializations."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T> struct Wrap {};
template<class T, class U = Wrap<T>, class V = Wrap<U>> struct Box {};
template<class...> struct Choice {
  static constexpr int value = 0;
};
template<class T, class U> struct Choice<Box<T, U, Wrap<U>>> {
  static constexpr int value = 1;
};
template<class T> struct Choice<Box<T>> {
  static constexpr int value = 42;
};
int main() { return Choice<Box<int>>::value; }
