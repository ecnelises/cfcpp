/* cf-test
purpose = "Give the range declaration a fresh structured binding each time"
clauses = ["stmt.expand", "dcl.struct.bind"]
mode = "run"
result = 42
years = [26]
*/
struct P {
  int x, y;
};
int main() {
  P a[] = {{1, 2}, {19, 20}};
  int n = 0;
  template for (auto [x, y] : a) { n += x + y; }
  return n;
}
