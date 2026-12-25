/* cf-test
purpose = "Unscoped enumerations in both operand orders designate integral pointer offsets and array positions"
clauses = ["expr.add", "expr.sub"]
mode = "run"
result = 42
*/
enum Index : unsigned char { zero, one, two };
int main() {
  int a[] = {10, 11, 12};
  const Index index = two;
  auto p = index + a;
  return *(p - one) + *(a + one) + a[zero] + zero[a];
}
