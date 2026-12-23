/* cf-test
purpose = "Resolve a member function called before its out-of-class definition."
clauses = ["temp.mem.func","temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct S {
  int f(T);
};
int read() {
  S<int> s;
  return s.f(42);
}
template <class U> int S<U>::f(U u) { return u; }
int main() { return read(); }
