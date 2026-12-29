/* cf-test
purpose = "Overload resolution in an override uses the complete set of member declarations."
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

  Hook<Box> h;
  int work(int n) { return n + 2; }
  int work(char n) { return 1; }
};
int main() {
  Box<int> x;
  x.h.p = &x;
  Base *b = &x.h;
  return b->run();
}
