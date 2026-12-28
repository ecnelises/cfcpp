/* cf-test
purpose = "Destroy a shared base while unwinding an out-of-line destructor body."
clauses = ["class.dtor", "class.mi", "basic.link", "except.ctor"]
units = ["units/virtual_dtor_replacement.cc"]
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
V::~V() noexcept(false) { state = 11; }
int main() {
  try {
    D obj;
  } catch (int n) {
    return state + n;
  }
  return 1;
}
