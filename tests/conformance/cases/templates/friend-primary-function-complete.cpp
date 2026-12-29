/* cf-test
purpose = "Delay a requested body through completion of a class specialization."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> int f(T);
int prior() { return f(2); }
template<class U> struct X {
  template<class V> friend int f(V) { return n; }
  static constexpr int n = 42;
};
int main() {
  X<int> x;
  return prior();
}
