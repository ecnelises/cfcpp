/* cf-test
purpose = "Respect a body request that precedes an out-of-class definition."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
int n = 0;
template <class T> struct X {
  ~X();
};
int f() {
  X<int> x;
  return 0;
}
template <class T> X<T>::~X() { n = 42; }
int main() {
  f();
  return n;
}
