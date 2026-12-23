/* cf-test
purpose = "Conjugate the first vector in a complex dot product."
clauses = ["linalg.algs.blas1.dot"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <complex>
#include <execution>
#include <linalg>
using namespace std;
using namespace std::linalg;
int main() {
  using C = complex<double>;
  C a[] = {{1, 2}, {3, -4}};
  C b[] = {{3, -1}, {0, 2}};
  if (dot(mdspan(a), mdspan(b)) != C(13, 11))
    return 1;
  if (dotc(execution::seq, mdspan(a), mdspan(b)) != C(-7, -1))
    return 2;
  if (dotc(mdspan(a), mdspan(a)) != C(30, 0))
    return 3;
  return 42;
}
