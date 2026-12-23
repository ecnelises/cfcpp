/* cf-test
purpose = "Destroy range initializer temporaries in reverse order after the loop."
clauses = ["stmt.ranged", "class.temporary"]
mode = "run"
result = 42
years = [23, 26]
*/
int log_value = 0;
struct Guard {
  int id;
  ~Guard() { log_value = 10 * log_value + id; }
};
int main() {
  int data[2]{19, 23};
  int sum = 0;
  for (Guard outer{3}; int n : (Guard{1}, Guard{2}, data)) {
    if (log_value)
      return 1;
    sum += n;
    continue;
  }
  return log_value == 213 ? sum : 2;
}
