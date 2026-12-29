/* cf-test
purpose = "Complete distinct specializations while retaining the lookup bindings of each pending override."
clauses = ["temp.inst", "temp.point", "class.virtual"]
mode = "run"
result = 42
*/
struct Base {
  virtual int run() = 0;
};
template<class C> struct Hook : Base {
  C *p;
  int run() override { return p->work(42); }
};

template<class T> struct Box {

  Hook<Box> h;
  Hook<Box<char>> k;
  int work(int n) { return n; }
};
int main() {
  Box<int> x;
  Box<char> y;
  x.h.p = &x;
  x.k.p = &y;
  Base *a = &x.h, *b = &x.k;
  return a->run() + b->run() - 42;
}
