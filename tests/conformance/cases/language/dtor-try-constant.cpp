/* cf-test
purpose = "A constexpr destructor can handle the failure of a member destructor in C++26 constant evaluation."
clauses = ["expr.const", "except.pre", "except.handle", "except.ctor", "class.dtor"]
mode = "diagnose"
[cxx20]
code = "E.constexpr"
[cxx23]
code = "E.constexpr"
[cxx26]
mode = "constexpr"
*/
struct Part {
  int n;
  constexpr ~Part() noexcept(false) {
    if (n > 0)
      throw n; // cf-fail
  }
};
struct Value {
  Part part;
  constexpr ~Value() noexcept(false) try {}
  catch (int n) { throw n + 2; }
};
constexpr int check() {
  try {
    Value v{{40}};
  } catch (int n) {
    return n;
  }
  return 0;
}
static_assert(check() == 42); // cf-call
