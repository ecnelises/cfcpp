/* cf-test
purpose = "Deduce aliased function references and references to pointer variables. Permit noexcept removal after deduction but reject strengthening and unrelated parameters."
clauses = ["temp.deduct.conv", "temp.alias", "conv.func", "conv.fctptr"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class R> using Signature = R(int);
template<class R> using Pointer = R (*)(int);
template<class R> using Safe = R (*)(int) noexcept;

int add(int n) { return n + 12; }
int inc(int n) noexcept { return n + 1; }
Pointer<int> variable = add;
struct Function {
  template<class T> operator Signature<T> &() const { return add; }
};
struct Address {
  template<class T> operator Pointer<T> &() const { return variable; }
};
struct SafeAddress {
  template<class T> operator Safe<T>() const { return inc; }
};

static_assert(!std::is_convertible_v<Address, Safe<int>>);
static_assert(!std::is_convertible_v<Function, int (*)(long)>);
int main() {
  int (*first)(int) = Function{};
  int (&second)(int) = Function{};
  int (*&slot)(int) = Address{};
  int (*third)(int) = SafeAddress{};
  if (first != &second || &slot != &variable || slot != first)
    return 1;
  slot = third;
  return second(variable(29));
}
