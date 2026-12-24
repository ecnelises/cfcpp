/* cf-test
purpose = "A constant array supplies constant structured bindings"
clauses = ["stmt.expand", "dcl.struct.bind"]
mode = "run"
result = 42
years = [26]
*/
constexpr int f() {
  constexpr int arr[] = {5, 7, 30};
  int sum = 0;
  template for (constexpr int x : arr) { sum += sizeof(char[x]); }
  return sum;
}
static_assert(f() == 42);
int main() { return f(); }
