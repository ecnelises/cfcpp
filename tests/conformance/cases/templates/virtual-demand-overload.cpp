/* cf-test
purpose = "Replace only the specialized virtual overload."
clauses = ["temp.expl.spec", "class.virtual"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f();
  virtual int f(int x) { return x; }
};
static_assert(sizeof(S<int>) > 0);
template<class T> int S<T>::f() { return 1; }
template<> int S<int>::f() { return 42; }
int main() {
  S<int> a;
  return a.f(10) == 10 ? a.f() : 0;
}
