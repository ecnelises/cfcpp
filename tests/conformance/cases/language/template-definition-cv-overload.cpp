/* cf-test
purpose = "Distinguish const and mutable member function definitions."
clauses = ["temp.mem.func","dcl.fct"]
mode = "run"
result = 42
*/
template <class T> struct X {
  int f();
  int f() const;
};
template <class T> int X<T>::f() { return 20; }
template <class T> int X<T>::f() const { return 22; }
int main() {
  const X<int> x{};
  return x.f() + X<int>().f();
}
