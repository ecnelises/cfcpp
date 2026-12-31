/* cf-test
purpose = "Use constraints after expanding aliases inside a class argument."
clauses = ["temp.spec.partial.order", "temp.deduct.partial", "temp.constr.order"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.order", "temp.deduct.partial", "temp.constr.order"]
*/
template<class T> using Ptr = T *;
template<class T, class U = Ptr<T>, class V = Ptr<U>> struct Box {};
template<class...> struct Choice {
  static constexpr int value = 0;
};
template<class T> struct Choice<Box<T, T *, T **>> {
  static constexpr int value = 1;
};
template<class T>
  requires(sizeof(T) > 0)
struct Choice<Box<T>> {
  static constexpr int value = 42;
};
int main() { return Choice<Box<int>>::value; }
