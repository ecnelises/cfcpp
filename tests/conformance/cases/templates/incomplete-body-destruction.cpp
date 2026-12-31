/* cf-test
purpose = "Destroy the wrapper during constant evaluation of an enclosing function."
clauses = ["temp.inst", "class.dtor"]
mode = "run"
result = 42
*/
struct X;
template<class T> struct A {
  int &v;
  constexpr ~A() { v = 42; }
};
template<class T> constexpr int g() {
  int n = 0;
  {
    A<T> a{n};
  }
  return n;
}
int f() {
  constexpr int n = g<X>();
  return n;
}
int main() { return f(); }
