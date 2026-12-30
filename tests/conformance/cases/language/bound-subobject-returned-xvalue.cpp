/* cf-test
purpose = "A function returning an rvalue reference does not extend its argument."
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
X &&forward(X &&x) { return static_cast<X &&>(x); }
const int &n = forward(X{1, 42}).n;
int main() { return destroyed == 1 ? 42 : 1; }
