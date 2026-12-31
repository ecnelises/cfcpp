/* cf-test
purpose = "Match a dependent alias against an explicit pointer."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T> using Ptr = T *;
template<class T, class U = Ptr<T>, class V = Ptr<U>> struct Choice {
  static constexpr int value = 0;
};
template<class T, class V> struct Choice<T, T *, V> {
  static constexpr int value = 1;
};
template<class T> struct Choice<T> {
  static constexpr int value = 42;
};
int main() { return Choice<int>::value; }
