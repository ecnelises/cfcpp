/* cf-test
purpose = "Detect an ambiguous nested pattern when the outer class has its own defaults."
clauses = ["temp.spec.partial.order", "temp.deduct.partial"]
mode = "diagnose"
code = "E.template.ambiguous"
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial"]
*/
template<class T> struct Wrap {};
template<class T, class U = T, class V = U *> struct Box {};
template<class T, class U = T, class V = U *> struct Choice {
  static constexpr int value = 0;
};
template<class T, class V> struct Choice<Wrap<Box<T, T, V>>> {
  static constexpr int value = 1;
};
template<class T, class U> struct Choice<Wrap<Box<T, U>>> {
  static constexpr int value = 42;
};
int main() { return Choice<Wrap<Box<int>>>::value; } // cf-fail
