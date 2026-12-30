/* cf-test
purpose = "Keep an out-of-line virtual primary available for the dispatch table."
clauses = ["temp.inst", "class.virtual"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f();
};
static_assert(sizeof(S<int>) > 0);
template<class T> int S<T>::f() { return 42; }
int main() {
  S<int> s;
  return s.f();
}
