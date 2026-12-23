/* cf-test
purpose = "An execution policy terminates when an element operation throws."
clauses = ["execpol.seq", "algorithms.parallel.exceptions", "linalg.algs.blas1.scal"]
mode = "vm-policy"
years = [26]
code = "E.vm.terminate"
*/
#include <execution>
#include <linalg>
struct Value {
  int n;
  friend Value operator*(int, Value) { throw 7; }
};
int main() {
  Value x[] = {{1}};
  try {
    std::linalg::scale(std::execution::seq, 2, std::mdspan(x)); // cf-fail
  } catch (...) {
    return 1;
  }
  return 0;
}
