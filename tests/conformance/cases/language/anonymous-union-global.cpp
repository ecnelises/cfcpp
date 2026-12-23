/* cf-test
purpose = "Keep an anonymous union variable at namespace scope local to its translation unit."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
static union {
  int i;
  char c;
};
int main() {
  i = 42;
  return i;
}
