/* cf-test
purpose = "Distinguish two polymorphic specializations with a long common prefix in casts and type comparisons."
clauses = ["expr.typeid", "expr.dynamic.cast", "type.info", "temp.type"]
mode = "run"
result = 42
hosted = true
*/
#include <typeinfo>

template <class A, class B> struct Node {};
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

struct Left {
  virtual int read() const { return -1; }
};
struct Right {
  virtual int read() const { return -2; }
};
template <class T, int N> struct Item : Left, Right {
  int read() const override { return N; }
};
using First = Item<T12, 40>;
using Second = Item<T12, 2>;
int read(Right &a, Left &b) {
  if (typeid(a) != typeid(First) || typeid(b) != typeid(Second))
    return 1;
  if (typeid(a) == typeid(b))
    return 2;
  if (!dynamic_cast<First *>(&a) || dynamic_cast<Second *>(&a))
    return 3;
  return a.read() + b.read();
}
int main() {
  First a;
  Second b;
  return read(a, b);
}
