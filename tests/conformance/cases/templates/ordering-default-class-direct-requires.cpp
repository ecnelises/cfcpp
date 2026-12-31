/* cf-test
purpose = "Compare constraints on structurally equivalent class specializations."
clauses = ["temp.spec.partial.order", "temp.deduct.partial", "temp.constr.order"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial", "temp.constr.order"]
*/
template<class T, class U = T, class V = U *> struct Choice {
  static constexpr int value = 0;
};
template<class T> struct Choice<T, T, T *> {
  static constexpr int value = 1;
};
template<class T>
  requires(sizeof(T) > 0)
struct Choice<T> {
  static constexpr int value = 42;
};
int main() { return Choice<int>::value; }
