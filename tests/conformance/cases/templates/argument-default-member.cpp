/* cf-test
purpose = "A static member default argument finds the class template argument"
clauses = ["temp.inst","dcl.fct.default"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct S {
  static int f(int x = T::value) { return x; }
};
struct X {
  static constexpr int value = 42;
};
int main() { return S<X>::f(); }
