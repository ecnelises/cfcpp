/* cf-test
purpose = "Each array element owns a complete virtual base destruction."
clauses = ["class.dtor", "class.mi", "basic.link", "expr.delete"]
units = ["units/virtual_dtor_array.cc"]
mode = "run"
result = 42
*/
extern int count;
struct V {
  ~V();
};
struct A : virtual V {
  ~A();
};
int count;
V::~V() { count += 4; }
int main() {
  auto q = new A[3];
  delete[] q;
  return count;
}
