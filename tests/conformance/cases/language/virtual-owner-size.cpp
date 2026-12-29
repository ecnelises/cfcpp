/* cf-test
purpose = "Resolve the size of the enclosing specialization only after its layout is complete."
clauses = ["temp.inst", "temp.point", "class.virtual"]
mode = "run"
result = 42
*/
struct Base {
  virtual int run() = 0;
};
template<class C> struct Hook : Base {
  C *p;
  int run() override { return sizeof(C) == sizeof(*p) ? 42 : 1; }
};

template<class T> struct Box {

  Hook<Box> h;
  T n;
};
int main() {
  Box<int> x;
  x.h.p = &x;
  Base *b = &x.h;
  return b->run();
}
