/* cf-test
purpose = "Bind an int reference to the first member of a standard-layout class."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
struct S {
  int value;
};
int main() {
  S x{42};
  int &a = (int &)x;
  return &a == &x.value ? a : 1;
}
