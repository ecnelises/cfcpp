/* cf-test
purpose = "Use an explicit this capture with a reference default."
clauses = ["class.base.init"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  int m = [&, this] { return n; }();
};
int main() { return X{}.m; }
