/* cf-test
purpose = "Retaining many exceptions keeps their payloads alive until the last owner releases each one."
clauses = ["propagation", "except.throw", "except.handle"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
int alive;
struct Error {
  int n;
  explicit Error(int v) : n(v) { ++alive; }
  Error(const Error &other) : Error(other.n) {}
  ~Error() { --alive; }
};
int main() {
  std::exception_ptr errors[48];
  for (int n = 0; n < 48; ++n) {
    try {
      throw Error(n);
    } catch (...) {
      errors[n] = std::current_exception();
    }
  }
  if (alive != 48)
    return 1;
  for (int n = 47; n >= 0; --n) {
    try {
      std::rethrow_exception(errors[n]);
    } catch (const Error &e) {
      if (e.n != n)
        return 2;
    }
    errors[n] = nullptr;
    if (alive != n)
      return 3;
  }
  return 42;
}
