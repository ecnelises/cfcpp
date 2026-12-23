/* cf-test
purpose = "Include both orders of a hidden friend template when ranking exact matches."
clauses = ["over.match.oper", "over.match.best"]
mode = "run"
result = 42
*/
struct X {
  template <class T> friend bool operator==(const X &, const T &) {
    return true;
  }
};
struct Y {};
bool operator==(long, Y) { return false; }
bool operator==(Y, const X *) { return false; }
int main() {
  X x;
  Y y;
  return y == x && x == y ? 42 : 1;
}
