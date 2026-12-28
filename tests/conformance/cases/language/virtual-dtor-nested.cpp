/* cf-test
purpose = "An indirect virtual base is destroyed once when a direct virtual base also has a destructor."
clauses = ["class.dtor", "class.mi", "basic.link"]
units = ["units/virtual_dtor_nested.cc"]
mode = "run"
result = 42
*/
extern int trace;
struct V {
  ~V();
};
struct A : virtual V {
  ~A();
};
struct C : virtual A {
  ~C();
};
int trace;
V::~V() { trace = trace * 10 + 3; }
int main() {
  {
    C c;
  }
  return trace == 123 ? 42 : 1;
}
