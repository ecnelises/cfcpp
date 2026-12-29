/* cf-test
purpose = "An inner virtual method can name a later qualified type alias."
clauses = ["temp.inst", "temp.point", "class.virtual"]
mode = "run"
result = 42
*/
struct Base {
  virtual int run() = 0;
};
template<class C> struct Hook : Base {
  C *p;
  int run() override { return sizeof(typename C::P) + 38; }
};

template<class T> struct Box {

  Hook<Box> h;
  using P = T;
};
int main() {
  Box<int> x;
  x.h.p = &x;
  Base *b = &x.h;
  return b->run();
}
