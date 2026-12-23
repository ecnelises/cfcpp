/* cf-test
purpose = "Keep temporaries bound through a reference-returning call alive until break."
clauses = ["stmt.ranged", "class.temporary"]
mode = "run"
result = 42
years = [23, 26]
*/
int alive = 0;
struct Range {
  int data[2]{19, 23};
  Range() { ++alive; }
  ~Range() { --alive; }
  const int *begin() const { return data; }
  const int *end() const { return data + 2; }
};
const Range &pass(const Range &r) { return r; }
int main() {
  int sum = 0;
  for (int n : pass(Range{})) {
    if (alive != 1)
      return 1;
    sum += n;
    if (n == 23)
      break;
  }
  return alive == 0 ? sum : 2;
}
