/* cf-test
purpose = "Arrays of different element types can be exchanged when their elements have a suitable swap"
clauses = ["concept.swappable"]
mode = "run"
result = 42
hosted = true
*/
#include <concepts>
struct Y {
  int n;
};
struct X {
  int n;
  friend void swap(X &x, Y &y) { std::ranges::swap(x.n, y.n); }
};
int main() {
  X a[2] = {{1}, {2}};
  Y b[2] = {{41}, {42}};
  std::ranges::swap(a, b);
  return a[1].n;
}
