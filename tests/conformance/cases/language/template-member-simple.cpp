/* cf-test
purpose = "Define a class template member function in the enclosing namespace."
clauses = ["temp.mem.func"]
mode = "run"
result = 42
*/
template <class T> struct S {
  T f(T);
};
template <class T> T S<T>::f(T x) { return x + 1; }
int main() {
  S<int> s;
  return s.f(41);
}
