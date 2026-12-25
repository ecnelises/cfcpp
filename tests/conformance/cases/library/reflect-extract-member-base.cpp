/* cf-test
purpose = "Extract base-class data and member function pointers as derived member pointers at nonzero base offset via std::meta::extract."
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

int main() {
  constexpr auto mp_data = std::meta::extract<int Derived::*>(^^Base::val);
  constexpr auto mp_fn = std::meta::extract<int (Derived::*)() const>(^^Base::get);
  Derived d{};
  if (d.*mp_data != 20)
    return 1;
  return (d.*mp_fn)();
}
