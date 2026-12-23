/* cf-test
purpose = "Retain template and function default arguments declared inside the class."
clauses = ["temp.mem","temp.param","dcl.fct.default"]
mode = "run"
result = 42
*/
template <class T> struct X {
  template <class U = int> int f(U x = 42);
};
template <class T> template <class V> int X<T>::f(V v) { return v; }
int main() {
  X<char> x;
  return x.f();
}
