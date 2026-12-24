/* cf-test
purpose = "Complete a non-template owner before instantiating a dependent override"
clauses = ["temp.inst", "temp.point", "class.virtual"]
mode = "run"
result = 42
*/
struct Base {
  virtual int run() = 0;
};
template <class T> struct Inner : Base {
  T *t;
  int run() override { return t->work(40); }
};
struct Outer {
  Inner<Outer> i;
  template <class U> int work(U n) { return n + 2; }
};
int main() {
  Outer a;
  a.i.t = &a;
  return a.i.run();
}
