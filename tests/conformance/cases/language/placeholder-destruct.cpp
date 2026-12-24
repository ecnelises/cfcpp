/* cf-test
purpose = "Destroy both placeholder objects in reverse order."
clauses = ["basic.scope.scope", "class.dtor"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  int &n;
  int i;
  ~X() { n = 10 * n + i; }
};
int main() {
  int n = 0;
  {
    X _{n, 2};
    X _{n, 4};
  }
  return n;
}
