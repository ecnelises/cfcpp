/* cf-test
purpose = "A failed error construction leaves a void result successful and able to accept a later error."
clauses = ["expected.void.assign","expected.void.obs"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
struct Failure {
  int n;
  Failure(int i) : n(i) {
    if (!i)
      throw 1;
  }
  Failure(const Failure &other) : n(other.n) {}
  Failure &operator=(int i) {
    n = i;
    return *this;
  }
};
int main() {
  std::expected<void, Failure> x;
  try {
    x = std::unexpected(0);
    return 1;
  } catch (int n) {
    if (n != 1 || !x)
      return 2;
  }
  x = std::unexpected(40);
  auto y = x;
  x.emplace();
  if (!x || y)
    return 3;
  return y.error().n + x.error_or(2).n;
}
