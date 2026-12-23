/* cf-test
purpose = "The array conversion constraint excludes slicing and removing const."
clauses = ["span.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <span>
struct A {
  int x;
};
struct B : A {
  int y;
};
int main() {
  using S = std::span<A>;
  return (std::is_constructible_v<S, B *, int> +
          2 * std::is_constructible_v<S, B(&)[2]> +
          4 * std::is_constructible_v<S, std::array<B, 2> &> +
          8 * std::is_constructible_v<S, std::span<B>> +
          16 * std::is_constructible_v<S, const A(&)[2]> +
          32 * std::is_constructible_v<S, A(&)[2]>) == 32
             ? 42
             : 0;
}
