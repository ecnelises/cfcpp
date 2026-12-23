#include <cstdio>
#include <linalg>

using namespace std::linalg;
using Shape = std::dims<2, int>;
using Columns = std::mdspan<int, Shape, std::layout_left>;

unsigned state = 5050;
int draw(int n) {
  state = state * 1664525 + 1013904223;
  return int((state >> 8) % unsigned(n));
}

// Keep a full row-major reference triangle, including its mathematical
// diagonal. The view has poison values in every unused storage location.
// The right-hand sides use a different physical layout.
template <class T, class D> bool check(T t, D d, int n, int m) {
  constexpr bool lower = std::is_same_v<T, lower_triangle_t>;
  constexpr bool implicit = std::is_same_v<D, implicit_unit_diagonal_t>;
  int a[64], ref[64], b[64], l[64], r[64], g[64];
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      bool stored = lower ? j < i : j > i;
      int value = i == j ? 1 + draw(3) : draw(7) - 3;
      ref[i * n + j] = stored ? value : i == j ? (implicit ? 1 : value) : 0;
      a[i * n + j] = stored || (!implicit && i == j) ? value : 101;
    }
  }
  for (int k = 0; k < m * n; ++k)
    b[k] = l[k] = r[k] = draw(17) - 8;
  std::mdspan A(a, n, n);
  Columns B(b, n, m), L(l, n, m);
  std::mdspan R(r, m, n);
  triangular_matrix_left_product(A, t, d, L);
  triangular_matrix_right_product(A, t, d, R);
  for (int k = 0; k < m; ++k)
    for (int i = 0; i < n; ++i) {
      int left = 0, right = 0;
      for (int j = 0; j < n; ++j) {
        left += ref[i * n + j] * b[k * n + j];
        right += b[k * n + j] * ref[j * n + i];
      }
      if (l[k * n + i] != left || r[k * n + i] != right)
        return false;
    }
  triangular_matrix_matrix_left_solve(A, t, d, L);
  triangular_matrix_matrix_right_solve(A, t, d, R);
  for (int k = 0; k < m * n; ++k)
    if (b[k] != l[k] || b[k] != r[k])
      return false;

  // Accumulate a scaled update in the requested half of a Gram matrix.
  std::mdspan G(g, n, n);
  matrix_product(B, transposed(B), G);
  symmetric_matrix_rank_k_update(-3, B, G, G, t);
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < n; ++j) {
      int dot = 0;
      for (int k = 0; k < m; ++k)
        dot += b[k * n + i] * b[k * n + j];
      if (g[i * n + j] != ((lower ? j <= i : j >= i) ? -2 * dot : dot))
        return false;
    }
  return true;
}

int main() {
  for (int round = 0; round < 256; ++round)
    for (int n = 0; n <= 8; ++n) {
      int m = draw(9);
      if (!check(lower_triangle, explicit_diagonal, n, m) ||
          !check(upper_triangle, explicit_diagonal, n, m) ||
          !check(lower_triangle, implicit_unit_diagonal, n, m) ||
          !check(upper_triangle, implicit_unit_diagonal, n, m)) {
        std::printf("mismatch at round %d with %d rows and %d columns\n", round,
                    n, m);
        return 1;
      }
    }
  std::puts("9216 matrix systems");
}
