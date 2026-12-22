/* cf-test
purpose = "A nullptr_t glvalue converts to a null pointer without reading its stored value"
clauses = ["conv.lval","conv.ptr"]
mode = "run"
result = 42
*/
int main() {
  decltype(nullptr) n;
  int *p = n;
  return p == nullptr ? 42 : 0;
}
