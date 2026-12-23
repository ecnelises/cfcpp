/* cf-test
purpose = "Installing an exception mask tests existing state and preserves the new mask."
clauses = ["iostate.flags","ios.failure"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
int main() {
  std::ios s(nullptr);
  try {
    s.exceptions(std::ios::badbit);
  } catch (const std::ios_base::failure &f) {
    return f.code() == std::io_errc::stream && s.bad() &&
                   s.exceptions() == s.badbit
               ? 42
               : 0;
  }
  return 1;
}
