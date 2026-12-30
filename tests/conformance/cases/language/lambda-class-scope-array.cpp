/* cf-test
purpose = "Read two elements of an earlier array member."
clauses = ["class.base.init"]
mode = "run"
result = 42
*/
struct X {
  int n[2] = {20, 22};
  int m = [&] { return n[0] + n[1]; }();
};
int main() { return X{}.m; }
