/* cf-test
purpose = "Keep construction order when two initializer expressions are reused for automatic objects."
clauses = ["class.temporary"]
mode = "run"
result = 42
stdout = "4321"
hosted = true
*/
extern "C" int putchar(int);
int n;
struct G {
  int id;
  G() : id(++n) {}
  ~G() { putchar('0' + id); }
};
struct A {
  const G &x = G{}, &y = G{};
};
int main() {
  {
    A a[2] = {{}, {}};
    if (n != 4)
      return 1;
  }
  return 42;
}
