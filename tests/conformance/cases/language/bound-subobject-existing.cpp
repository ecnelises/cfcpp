/* cf-test
purpose = "A cast of a named object must not create a replacement object."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int destroyed = 0;
struct X {
  int pad;
  int n;
  ~X() { ++destroyed; }
};
X x{1, 40};
const int &v = static_cast<X &&>(x).n;
int main() {
  x.n += 2;
  return &v == &x.n ? v : 1;
}
