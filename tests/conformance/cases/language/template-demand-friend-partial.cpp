/* cf-test
purpose = "Select a later partial specialization when the friend is needed."
clauses = ["temp.inst","class.friend"]
mode = "run"
result = 42
*/
template <class T> struct B {
  static_assert(sizeof(T) == 1);
};
template <class T> class A {
  int i = 42;
  friend struct B<T>;
};
A<int *> x;
template <class T> struct B<T *> {
  static int tag() { return x.i; }
};
int main() { return B<int *>::tag(); }
