/* cf-test
purpose = "Use an alias declaration to introduce the range variable type."
clauses = ["stmt.ranged", "stmt.iter.general"]
mode = "run"
result = 42
years = [23, 26]
*/
int main() {
  int data[]{19, 23};
  int sum = 0;
  for (using Int = int; Int n : data)
    sum += n;
  return sum;
}
