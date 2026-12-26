/* cf-test
purpose = "A nested block can bind a pack with the same name while the outer pack is still in scope."
clauses = ["dcl.struct.bind", "basic.scope.scope"]
mode = "run"
result = 42
years = [26]
*/
struct Pair { int a, b; };
template<class T> int sum(T item) {
  auto [...values] = item;
  int total = 0;
  {
    auto [x, ...values] = item;
    static_assert(sizeof...(values) == 1);
    total += values...[0];
  }
  static_assert(sizeof...(values) == 2);
  return total + values...[0];
}
int main() { return sum(Pair{16, 26}); }
