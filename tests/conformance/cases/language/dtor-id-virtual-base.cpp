/* cf-test
purpose = "Follow the virtual base adjustment for an explicitly qualified destructor."
clauses = ["expr.prim.id.dtor", "expr.prim.id.qual", "class.mi"]
mode = "run"
result = 42
*/
int data;
template<int N> struct Base {
  int n = N;
  virtual ~Base() { data = n; }
};
struct Derived : virtual Base<42> {
  ~Derived() override { n = 3; }
};
union Storage {
  Derived d;
  Storage() : d() {}
  ~Storage() {}
};
int main() {
  Storage x;
  x.d.Base<42>::~Base<42>();
  return data;
}
