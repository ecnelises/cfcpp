/* cf-test
purpose = "Extract function pointers from captureless lambdas via std::meta::extract and reject capturing or mismatched lambdas."
clauses = ["meta.reflection.extract", "expr.prim.lambda"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>

constexpr auto add_lambda = [](int a, int b) constexpr noexcept {
  return a + b;
};

constexpr auto capturing_lambda = [c = 10](int x) constexpr { return x + c; };

consteval bool test_rejects() {
  bool bad_cap = false, bad_sig = false;
  try {
    (void)std::meta::extract<int (*)(int)>(^^capturing_lambda);
  } catch (const std::meta::exception &) {
    bad_cap = true;
  }
  try {
    (void)std::meta::extract<double (*)(int)>(^^add_lambda);
  } catch (const std::meta::exception &) {
    bad_sig = true;
  }
  return bad_cap && bad_sig;
}

static_assert(test_rejects());

int main() {
  constexpr int (*fp)(int, int) =
      std::meta::extract<int (*)(int, int)>(^^add_lambda);
  constexpr int (*fp_val)(int, int) =
      std::meta::extract<int (*)(int, int)>(
          std::meta::reflect_constant(add_lambda));
  if (fp(17, 25) != 42)
    return 1;
  return fp_val(20, 22);
}
