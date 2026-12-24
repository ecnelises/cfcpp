/* cf-test
purpose = "Retain the body of a template called by a virtual specialization"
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
template <class T> struct Outer {
  template <class U> int work(U n) { return n + 2; }
  Inner<Outer> i;
};
int main() {
  Outer<int> a;
  a.i.t = &a;
  Base *p = &a.i;
  return p->run();
}
