/* cf-test
purpose = "Constant evaluation can execute repeated default initialization of array elements."
clauses = ["dcl.init","class.default.ctor"]
mode = "run"
result = 42
*/
struct X {
  int n = 21;
};
constexpr int f() {
  X a[2];
  return a[0].n + a[1].n;
}
static_assert(f() == 42);
int main() { return f(); }
