/* cf-test
purpose = "Resolve a member template called before its out-of-class definition."
clauses = ["temp.mem","temp.inst"]
mode = "run"
result = 42
*/
struct S {
  template <class T> int f(T);
};
int read() {
  S s;
  return s.f(42);
}
template <class U> int S::f(U u) { return u; }
int main() { return read(); }
