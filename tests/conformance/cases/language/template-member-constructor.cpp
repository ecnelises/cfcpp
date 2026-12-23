/* cf-test
purpose = "Match the injected class name of a constructor defined outside its class."
clauses = ["temp.mem.func","class.ctor"]
mode = "run"
result = 42
*/
template <class T> struct S {
  T x;
  S(T);
};
template <class T> S<T>::S(T y) : x(y) {}
int main() {
  S<int> s(42);
  return s.x;
}
