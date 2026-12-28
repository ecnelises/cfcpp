/* cf-test
purpose = "Both arms run their destructor bodies before the shared subobject is destroyed once."
clauses = ["class.dtor", "class.mi", "basic.link"]
units = ["units/virtual_dtor_diamond.cc"]
mode = "run"
result = 42
*/
extern int n;
struct V {
  ~V();
};
struct A : virtual V {
  ~A();
};
struct B : virtual V {
  ~B();
};
int n;
V::~V() { n += 30; }
struct D : A, B {
  int pad[5];
};
int main() {
  {
    D d;
  }
  return n;
}
