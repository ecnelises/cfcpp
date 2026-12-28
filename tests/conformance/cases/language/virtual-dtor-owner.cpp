/* cf-test
purpose = "A data member and a base of the same type have different virtual base cleanup responsibilities."
clauses = ["class.dtor", "class.mi", "basic.link"]
units = ["units/virtual_dtor_owner.cc"]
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
int trace;
V::~V() { trace = trace * 10 + 2; }
struct X : A {
  A member;
};
int main() {
  {
    X value;
  }
  return trace == 1212 ? 42 : 1;
}
