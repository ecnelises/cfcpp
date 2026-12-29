/* cf-test
purpose = "An intervening block variable does not hide the qualifier."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
struct M {
  using A = int;
};
int main() {
  int M = 1;
  M::A x = 42;
  return x;
}
