/* cf-test
purpose = "An aggregate array destroys exactly the elements whose initialization has completed."
clauses = ["except.ctor","dcl.init.aggr"]
mode = "run"
result = 42
hosted = false
*/
int n;
struct Part {
  int id;
  ~Part() { n = 10 * n + id; }
};
int fail() { throw 21; }
int main() {
  try {
    Part arr[]{{1}, {2}, {fail()}};
  } catch (int x) {
    return x + n;
  }
  return 1;
}
