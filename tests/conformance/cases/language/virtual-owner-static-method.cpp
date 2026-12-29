/* cf-test
purpose = "A virtual override finds the enclosing specialization static member after layout."
clauses = ["temp.inst", "temp.point", "class.virtual"]
mode = "run"
result = 42
*/
struct Base {
  virtual int run() = 0;
};
template<class C> struct Hook : Base {
  C *p;
  int run() override { return C::work(40); }
};

template<class T> struct Box {

  Hook<Box> h;
  static int work(int i) { return i + 2; }
};
int main() {
  Box<int> x;
  x.h.p = &x;
  Base *b = &x.h;
  return b->run();
}
