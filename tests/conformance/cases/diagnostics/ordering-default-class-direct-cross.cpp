/* cf-test
purpose = "Keep two independent class argument restrictions unordered."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "diagnose"
code = "E.template.ambiguous"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T, class U = T, class V = U *> struct Choice {
  static constexpr int value = 0;
};
template<class T, class V> struct Choice<T, T, V> {
  static constexpr int value = 1;
};
template<class T, class U> struct Choice<T, U> {
  static constexpr int value = 42;
};
int main() { return Choice<int>::value; } // cf-fail
