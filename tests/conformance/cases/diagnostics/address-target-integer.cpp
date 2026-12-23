/* cf-test
purpose = "Only a null pointer constant permits this integral static cast to a pointer."
clauses = ["expr.static.cast","conv.ptr"]
mode = "diagnose"
code = "E.sema"
*/
int main() {
  int *p = static_cast<int *>(1); // cf-fail
  return *p;
}
