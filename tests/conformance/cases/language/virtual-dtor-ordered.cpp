/* cf-test
purpose = "Execute the out-of-line destructor and the client-defined virtual base destructor once each."
clauses = ["class.dtor", "class.mi", "basic.link"]
units = ["units/virtual_dtor_ordered.cc"]
mode = "run"
result = 42
*/
extern int s;
struct V {
  ~V();
};
struct A : virtual V {
  ~A();
};
int s;
V::~V() { s += 40; }
int main() {
  {
    A a;
  }
  return s;
}
