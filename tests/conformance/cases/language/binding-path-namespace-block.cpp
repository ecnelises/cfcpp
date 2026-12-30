/* cf-test
purpose = "Destroy the selected block-scope owner before an earlier namespace-scope owner."
clauses = ["basic.start.term"]
mode = "run"
result = 42
stdout = "21"
hosted = true
*/
#include <cstdio>
struct A {
  int a, b;
  int key;
  A(int v, int i) : a(v), b(v + 1), key(i) {}
  ~A() { std::putchar('0' + key); }
};
bool flag() { return true; }
const int &first = flag() ? A(20, 1).a : A(7, 8).b;
int main() {
  static const int &second = flag() ? A(21, 2).b : A(20, 9).a;
  return first + second;
}
