/* cf-test
purpose = "Extract member pointers in their declaring class, reject direct extraction as derived pointers, and verify the subsequent nonzero base adjustment."
clauses = ["meta.reflection.extract", "conv.mem"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>

struct Pad {
  int pad = 99;
};
struct Base {
  int val = 20;
  int get() const { return val + 22; }
};
struct Derived : Pad, Base {
  int extra = 5;
};

consteval bool rejects_data() {
  try {
    (void)std::meta::extract<int Derived::*>(^^Base::val);
  } catch (const std::meta::exception &) {
    return true;
  }
  return false;
}
consteval bool rejects_method() {
  try {
    (void)std::meta::extract<int (Derived::*)() const>(^^Base::get);
  } catch (const std::meta::exception &) {
    return true;
  }
  return false;
}
static_assert(rejects_data() && rejects_method());

int main() {
  constexpr int Derived::*mp_data = std::meta::extract<int Base::*>(^^Base::val);
  constexpr int (Derived::*mp_fn)() const =
      std::meta::extract<int (Base::*)() const>(^^Base::get);
  Derived d{};
  if (d.*mp_data != 20)
    return 1;
  return (d.*mp_fn)();
}
