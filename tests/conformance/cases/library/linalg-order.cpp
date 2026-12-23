/* cf-test
purpose = "Multiply quaternion inverses on the proper side of the residual."
clauses = ["linalg.algs.blas3.trsm", "linalg.algs.blas3.inplacetrsm", "linalg.reqs.alg"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
struct Q {
  int w, x, y, z;
  void operator-=(Q r) {
    w -= r.w;
    x -= r.x;
    y -= r.y;
    z -= r.z;
  }
  void operator+=(Q r) {
    w += r.w;
    x += r.x;
    y += r.y;
    z += r.z;
  }
};
Q operator*(Q a, Q b) {
  return {a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
          a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
          a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
          a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w};
}
int main() {
  Q i{0, 1, 0, 0}, j{0, 0, 1, 0};
  Q x[]{i}, y[]{j}, r[1]{};
  mdspan a(x, 1, 1);
  mdspan b(y, 1, 1);
  mdspan c(r, 1, 1);
  auto div = [](Q v, Q u) { return v * Q{u.w, -u.x, -u.y, -u.z}; };
  triangular_matrix_matrix_left_solve(a, upper_triangle, explicit_diagonal, b,
                                      c, div);
  if (r[0].z != -1)
    return 1;
  triangular_matrix_left_product(a, upper_triangle, explicit_diagonal, c);
  if (r[0].y != 1)
    return 2;
  triangular_matrix_matrix_right_solve(a, upper_triangle, explicit_diagonal, c,
                                       div);
  if (r[0].z != 1)
    return 3;
  triangular_matrix_right_product(a, upper_triangle, explicit_diagonal, c);
  return r[0].y == 1 ? 42 : 4;
}
