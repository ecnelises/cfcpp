/* cf-test
purpose = "Destroy the four independently extended static objects in reverse completion order."
clauses = ["class.temporary", "basic.start.term"]
mode = "run"
result = 42
stdout = "4321"
hosted = true
*/
extern "C" int putchar(int);
int k;
struct D {
  int n = ++k;
  ~D() { putchar('0' + n); }
};
struct R {
  const D &a = D{}, &b = D{};
};
R r[2]{};
int main() { return k == 4 ? 42 : 1; }
