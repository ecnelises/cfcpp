/* cf-test
purpose = "Unlisted array elements invoke their own constructors after the leading explicit initializer."
clauses = ["dcl.init","class.default.ctor"]
mode = "run"
result = 42
*/
int count;
struct T {
  int n;
  T(int i) : n(i) {}
  T() : n(++count) {}
};
int main() {
  T a[3]{{39}};
  return a[0].n + a[1].n + a[2].n;
}
