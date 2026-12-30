/* cf-test
purpose = "Bind a constant from one argument and substitute it into arithmetic in another."
clauses = ["temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T, int N = 2> struct Box {
  int n = 42;
};
using B = Box<int>;
template<int N> int f(Box<int, N>, Box<int, N + 1> *p) { return 42; }
int main() { return f(B{}, nullptr); }
