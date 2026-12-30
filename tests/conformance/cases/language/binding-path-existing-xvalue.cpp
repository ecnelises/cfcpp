/* cf-test
purpose = "Choose a newly constructed object over a preexisting xvalue."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int live;
struct D {
  int value;
  D(int n) : value(n) { ++live; }
  ~D() { --live; }
};
int existing = 1;
bool yes() { return true; }
const int &r = yes() ? D(42).value : static_cast<int &&>(existing);
int main() {
  if (live != 1)
    return 4;
  return r;
}
