/* cf-test
purpose = "Modify an automatic variable through a constant reference"
clauses = ["expr.const.init"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int x = 0;
  constexpr int &y = x;
  y = 42;
  return x;
}
