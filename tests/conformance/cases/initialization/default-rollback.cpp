/* cf-test
purpose = "An array whose third constructor throws destroys elements two and one in sequence."
clauses = ["dcl.init","class.default.ctor"]
mode = "run"
result = 42
*/
int n;
struct T {
  int x = ++n;
  T() {
    if (x == 3)
      throw 21;
  }
  ~T() { n = 10 * n + x; }
};
int main() {
  try {
    T a[42];
  } catch (int v) {
    return n == 321 ? v + 21 : 1;
  }
  return 2;
}
