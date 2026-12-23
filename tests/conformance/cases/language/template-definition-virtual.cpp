/* cf-test
purpose = "Preserve virtual dispatch for a separately defined virtual member."
clauses = ["temp.mem.func","class.virtual"]
mode = "run"
result = 42
*/
template <class T> struct X {
  virtual int f();
};
template <class U> int X<U>::f() { return 42; }
int main() {
  X<int> x;
  X<int> &r = x;
  return r.f();
}
