/* cf-test
purpose = "A qualified explicit destructor call bypasses a virtual final overrider."
clauses = ["expr.ref", "basic.lookup.qual", "class.dtor", "class.virtual"]
mode = "run"
result = 42
*/
int count;
struct Base {
  virtual ~Base() { count += 42; }
};
struct D : Base {
  ~D() { count += 3; }
};
union Storage {
  D value;
  Storage() : value() {}
  ~Storage() {}
};
int main() {
  Storage s;
  Base *p = &s.value;
  p->Base::~Base();
  return count;
}
