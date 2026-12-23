/* cf-test
purpose = "The dynamic type in a virtual parent tracks construction and destruction."
clauses = ["class.mi","class.cdtor","expr.typeid"]
mode = "run"
result = 42
hosted = true
*/
#include <typeinfo>
int n = 0;
struct V {
  virtual ~V() = default;
};
struct A : virtual V {
  A() {
    V &v = *this;
    if (typeid(v) == typeid(A))
      n += 22;
  }
  ~A() {
    V &v = *this;
    if (typeid(v) == typeid(A))
      n += 20;
  }
};
struct D : A {
  int k[2];
};
int main() {
  {
    D d;
  }
  return n;
}
