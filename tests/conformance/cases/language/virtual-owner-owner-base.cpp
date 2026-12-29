/* cf-test
purpose = "Retain a virtual that depends on a static member template in a derived specialization."
clauses = ["temp.inst", "temp.point", "class.virtual"]
mode = "run"
result = 42
*/
template<class C> struct Hook {
  virtual int run() { return C::work(40); }
};
template<class T> struct Box : Hook<Box<T>> {
  template<class U> static int work(U n) { return n + 2; }
};
int main() {
  Box<int> x;
  Hook<Box<int>> &h = x;
  return h.run();
}
