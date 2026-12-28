/* cf-test
purpose = "A throwing derived constructor destroys a completed base and the virtual subobject exactly once."
clauses = ["class.dtor", "class.mi", "basic.link", "except.ctor"]
units = ["units/virtual_dtor_partial.cc"]
mode = "run"
result = 42
*/
extern int visits;
struct V {
  ~V();
};
struct A : virtual V {
  ~A();
};
int visits;
V::~V() { visits += 11; }
struct B : A {
  B() { throw 11; }
};
int main() {
  try {
    B b;
  } catch (int n) {
    return n + visits;
  }
  return 1;
}
