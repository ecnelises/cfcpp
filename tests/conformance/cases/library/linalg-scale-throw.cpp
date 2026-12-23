/* cf-test
purpose = "A non-policy scale lets an element exception reach the caller."
clauses = ["linalg.algs.blas1.scal"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
struct Value {
  int n;
  friend Value operator*(int, Value x) { throw x.n; }
};
int main() {
  Value x[] = {{42}};
  try {
    std::linalg::scale(2, std::mdspan(x));
  } catch (int i) {
    return i;
  }
  return 0;
}
