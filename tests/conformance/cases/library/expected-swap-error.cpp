/* cf-test
purpose = "When moving the error throws, swapping the mixed alternatives restores the backed-up value."
clauses = ["expected.object.swap"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
struct Failure {
  int n;
  Failure(int i) : n(i) {}
  Failure(Failure &&other) noexcept(false) : n(other.n) { throw 2; }
  Failure &operator=(Failure &&other) {
    n = other.n;
    return *this;
  }
};
int main() {
  std::expected<int, Failure> a(20), b(std::unexpect, 22);
  try {
    b.swap(a);
    return 1;
  } catch (int i) {
    if (i != 2 || !a || b)
      return 2;
    return *a + b.error().n;
  }
}
