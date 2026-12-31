/* cf-test
purpose = "Preserve the virtual override of a type whose structural name exceeds a private symbol."
clauses = ["class.virtual", "temp.type"]
mode = "run"
result = 42
*/
struct Base {
  virtual int id() { return 0; }
};
template <class A, class B> struct Node {};
template <class T> struct Child : Base {
  int id() override { return 42; }
};
struct Payload {};
using T1 = Node<Payload, Payload>;
using T2 = Node<T1, T1>;
using T3 = Node<T2, T2>;
using T4 = Node<T3, T3>;
using T5 = Node<T4, T4>;
using T6 = Node<T5, T5>;
using T7 = Node<T6, T6>;
using T8 = Node<T7, T7>;
using T9 = Node<T8, T8>;
using T10 = Node<T9, T9>;
using T11 = Node<T10, T10>;
using T12 = Node<T11, T11>;
int call(Base &x) { return x.id(); }
int main() {
  Child<T12> obj;
  return call(obj);
}
