/* cf-test
purpose = "The class of an array element can schedule a virtual body referring to its container."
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

template<class T> struct Box {

  Hook<Box> h[2];
  int work(T n) { return n + 2; }
};
int main() {
  Box<int> x;
  x.h[1].p = &x;
  Base &b = x.h[1];
  return b.run();
}
