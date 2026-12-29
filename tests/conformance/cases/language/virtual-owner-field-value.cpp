/* cf-test
purpose = "A dependent virtual override reads a field declared after the owning subobject."
clauses = ["temp.inst", "temp.point", "class.virtual"]
mode = "run"
result = 42
*/
struct Base {
  virtual int run() = 0;
};
template<class C> struct Hook : Base {
  C *p;
  int run() override { return p->n; }
};

template<class T> struct Box {

  Hook<Box> h;
  int n = 42;
};
int main() {
  Box<int> x;
  x.h.p = &x;
  Base *b = &x.h;
  return b->run();
}
