/* cf-test
purpose = "End unrelated comma operand lifetimes before the first C++20 iteration."
clauses = ["stmt.ranged", "class.temporary"]
mode = "run"
result = 42
years = [20]
*/
int destroyed = 0;
struct Guard { ~Guard() { ++destroyed; } };
int main() {
  int a[1]{42};
  for (auto n : (Guard{}, a))
    return destroyed == 1 ? n : 1;
  return 2;
}
