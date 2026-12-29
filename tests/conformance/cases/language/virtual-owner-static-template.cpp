/* cf-test
purpose = "The dependent nested override can call a later static member template."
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
  template<class U> static int work(U i) { return i + 2; }
};
int main() {
  Box<int> x;
  x.h.p = &x;
  Base *b = &x.h;
  return b->run();
}
