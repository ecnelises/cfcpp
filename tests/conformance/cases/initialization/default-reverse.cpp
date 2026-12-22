/* cf-test
purpose = "A large automatic array calls its element destructors in reverse construction order."
clauses = ["dcl.init","class.default.ctor"]
mode = "run"
result = 42
*/
int n;
struct T {
  int x;
  T() : x(++n) {}
  ~T() { n = n == x ? n - 1 : 100; }
};
int main() {
  {
    T a[42];
    if (n != 42)
      return 1;
  }
  return n == 0 ? 42 : 2;
}
