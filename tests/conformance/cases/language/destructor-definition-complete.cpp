/* cf-test
purpose = "Complete the opaque type before defining the virtual destructor and run the correct member cleanup."
clauses = ["class.dtor", "temp.inst", "expr.delete"]
mode = "run"
result = 42
hosted = true
*/
template<class T> struct Handle {
  T *p;
  ~Handle() { delete p; }
};
struct Impl;
struct Owner {
  Handle<Impl> h;
  virtual ~Owner();
};
int total;
struct Impl {
  ~Impl() { total = 42; }
};
Owner::~Owner() {}
int main() {
  { Owner x; x.h.p = new Impl; }
  return total;
}
