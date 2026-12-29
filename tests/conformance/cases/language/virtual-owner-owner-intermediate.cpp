/* cf-test
purpose = "An intervening class template forwards the delayed virtual use to its outer class."
clauses = ["temp.inst", "temp.point", "class.virtual"]
mode = "run"
result = 42
*/
struct Base {
  virtual int run() = 0;
};
template<class C> struct Hook : Base {
  C *p;
  int run() override { return p->work(40); }
};
template<class C> struct Layer {
  Hook<C> h;
};
template<class T> struct Box {

  Layer<Box> layer;
  int work(int n) { return n + 2; }
};
int main() {
  Box<int> x;
  x.layer.h.p = &x;
  Base &b = x.layer.h;
  return b.run();
}
