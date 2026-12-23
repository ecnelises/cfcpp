/* cf-test
purpose = "Defer the dependent body of an unused member function."
clauses = ["temp.inst","temp.mem.func"]
mode = "run"
result = 42
*/
template <class T> struct S {
  int valid();
  int unused();
};
template <class T> int S<T>::unused() { return T::missing; }
template <class X> int S<X>::valid() { return 42; }
int main() { return S<int>().valid(); }
