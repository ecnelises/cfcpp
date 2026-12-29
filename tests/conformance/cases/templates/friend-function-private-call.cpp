/* cf-test
purpose = "Permit the declared function to invoke a private member."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
namespace L {
int f(int);
namespace B {
class X {
  friend int L::f(int n);
  int plus(int n) { return n + 1; }
};
} // namespace B
} // namespace L
using namespace L;
using namespace B;
int L::f(int n) {
  X x;
  return x.plus(n);
}
int main() { return f(41); }
