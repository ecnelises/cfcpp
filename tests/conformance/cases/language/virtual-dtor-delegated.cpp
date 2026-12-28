/* cf-test
purpose = "After the target constructor succeeds, a throwing delegating body destroys the entire object."
clauses = ["class.dtor", "class.mi", "basic.link", "except.ctor"]
units = ["units/virtual_dtor_delegated.cc"]
mode = "run"
result = 42
*/
extern int visits;
struct V {
  ~V();
};
struct A : virtual V {
  A();
  A(int);
  ~A();
};
int visits;
V::~V() { visits += 20; }
int main() {
  try {
    A a;
  } catch (int n) {
    return n + visits;
  }
  return 1;
}
