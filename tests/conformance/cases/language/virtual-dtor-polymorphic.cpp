/* cf-test
purpose = "Virtual deletion across translation units destroys the shared subobject after the intermediate override."
clauses = ["class.dtor", "class.mi", "basic.link", "expr.delete"]
units = ["units/virtual_dtor_polymorphic.cc"]
mode = "run"
result = 42
*/
extern int trace;
struct V {
  ~V();
};
struct A : virtual V {
  virtual ~A();
};
int trace;
V::~V() { trace = trace * 10 + 3; }
struct Last : A {
  ~Last() override { trace = 1; }
};
int main() {
  A *a = new Last;
  delete a;
  return trace == 123 ? 42 : 1;
}
