/* cf-test
purpose = "Choose between members of differently laid out unrelated complete types."
clauses = ["class.temporary", "dcl.init.ref"]
mode = "run"
result = 42
*/
int live;
struct D {
  int value;
  D(int n) : value(n) { ++live; }
  ~D() { --live; }
};
struct E {
  char c;
  int value;
  E(int n) : value(n) { ++live; }
  ~E() { --live; }
};
int flag;
const int &r = flag ? D(3).value : E(42).value;
int main() {
  if (live != 1)
    return 3;
  return r;
}
