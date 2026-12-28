/* cf-test
purpose = "Explicit qualification suppresses virtual dispatch and selects a base specialization."
clauses = ["expr.prim.id.dtor", "expr.prim.id.qual", "class.virtual"]
mode = "run"
result = 42
*/
int data;
struct Prefix {
  int pad = 99;
};
template<int N> struct Base {
  int n = N;
  virtual ~Base() { data = n; }
};
struct Derived : Prefix, Base<42> {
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
