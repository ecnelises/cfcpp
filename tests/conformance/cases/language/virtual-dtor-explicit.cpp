/* cf-test
purpose = "An explicit qualified destructor call ends the complete object and its virtual base."
clauses = ["class.dtor", "class.mi", "basic.link"]
units = ["units/virtual_dtor_explicit.cc"]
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
#include <new>
int n;
V::~V() { n += 12; }
int main() {
  alignas(A) unsigned char buf[sizeof(A)];
  A *a = ::new (buf) A;
  a->A::~A();
  return n;
}
