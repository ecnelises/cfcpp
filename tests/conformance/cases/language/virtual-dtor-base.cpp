/* cf-test
purpose = "An intermediate destructor handler cannot intercept destruction of a shared base owned by an outer object."
clauses = ["class.dtor", "class.mi", "basic.link", "except.ctor"]
units = ["units/virtual_dtor_base.cc"]
mode = "run"
result = 42
*/
extern int state;
struct V {
  ~V() noexcept(false);
};
struct D : virtual V {
  ~D() noexcept(false);
};
int state;
V::~V() noexcept(false) {
  state = 12;
  throw 30;
}
struct X : D {};
int main() {
  try {
    X obj;
  } catch (int n) {
    return state + n;
  }
  return 1;
}
