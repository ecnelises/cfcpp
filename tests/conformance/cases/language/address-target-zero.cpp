/* cf-test
purpose = "Allow the literal zero to form object and function null pointer values."
clauses = ["expr.static.cast","conv.ptr"]
mode = "run"
result = 42
*/
int main() {
  int *p = static_cast<int *>(0);
  int (*f)() = static_cast<int (*)()>(0);
  return p == nullptr && f == nullptr ? 42 : 0;
}
