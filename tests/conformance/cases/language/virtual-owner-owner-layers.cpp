/* cf-test
purpose = "A dependent override waits through two intermediate classes for a later member template."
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
template<class C> struct W {
  Layer<C> layer;
};
template<class T> struct Box {

  W<Box> layer;
  template<class U> int work(U n) { return n + 2; }
};
int main() {
  Box<int> x;
  x.layer.layer.h.p = &x;
  Base &b = x.layer.layer.h;
  return b.run();
}
