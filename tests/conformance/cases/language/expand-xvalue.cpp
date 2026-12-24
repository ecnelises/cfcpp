/* cf-test
purpose = "Forward a temporary record member as an xvalue"
clauses = ["stmt.expand", "dcl.struct.bind"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  int v;
};
int pick(int &) { return 0; }
int pick(int &&) { return 42; }
int main() {
  int n = 0;
  template for (auto &&x : X{42}) { n = pick(static_cast<decltype(x)>(x)); }
  return n;
}
