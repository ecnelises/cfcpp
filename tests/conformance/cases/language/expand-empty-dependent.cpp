/* cf-test
purpose = "Keep dependent expressions valid inside empty template for expansions"
clauses = ["stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
struct Empty {};

int main() {
  int total = 42;
  template for (auto x : {}) {
    total += x.nonexistent();
  }
  Empty e{};
  template for (auto &&field : e) {
    total += field.nonexistent();
  }
  return total;
}
