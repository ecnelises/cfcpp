/* cf-test
purpose = "Apply array-to-pointer conversion before converting to a wide integer."
clauses = ["expr.cast", "conv.array"]
mode = "run"
result = 42
*/
int a[2];
using Word = unsigned long long;
int main() {
  auto u = (Word)a;
  return 42;
}
