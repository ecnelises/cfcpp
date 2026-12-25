/* cf-test
purpose = "Adding const at the intervening pointer permits nested qualification."
clauses = ["expr.static.cast", "conv.qual"]
mode = "run"
result = 42
*/
int main() {
  int n = 42;
  int* p = &n;
  auto q = static_cast<const int* const*>(&p);
  return **q;
}
