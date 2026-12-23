/* cf-test
purpose = "Destroy a class obtained by a conversion function."
clauses = ["class.conv.fct","class.temporary"]
mode = "run"
result = 42
*/
int total;
template <class T> struct X {
  int n;
  X(int i) : n(i) {}
  ~X() { total += n; }
};
struct Y {
  operator X<int>() const { return 42; }
};
void f(const X<int> &) {}
int main() {
  f(Y{});
  return total;
}
