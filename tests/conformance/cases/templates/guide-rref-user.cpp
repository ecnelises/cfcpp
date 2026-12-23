/* cf-test
purpose = "A user guide can deduce an lvalue reference argument for a class template."
clauses = ["over.match.class.deduct", "temp.deduct.call"]
mode = "run"
result = 42
*/
#include <type_traits>

template <class T> struct A {
  T data;
  A(T &&x) : data(x) {}
};
template <class U> A(U &&) -> A<U>;
int main() {
  int i = 40;
  A a(i);
  static_assert(std::is_same_v<decltype(a), A<int &>>);
  a.data += 2;
  return i;
}
