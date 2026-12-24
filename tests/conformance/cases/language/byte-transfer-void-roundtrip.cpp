/* cf-test
purpose = "Use a void pointer to reach a byte without losing its state."
clauses = ["basic.indet", "conv.ptr"]
mode = "run"
result = 42
*/
int main() {
  unsigned char x;
  void *p = &x;
  unsigned char y = *static_cast<unsigned char *>(p);
  y = 42;
  return y;
}
