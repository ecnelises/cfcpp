/* cf-test
purpose = "Keep the object containing the second member alive across entry to main."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int live;
struct A {
  int a, b;
  A(int v) : a(v), b(v + 1) { live += 1; }
  ~A() { live -= 1; }
};
bool flag() { return false; }
const int &result = flag() ? A(9).a : A(41).b;
int main() {
  if (live != 1)
    return 1;
  return result;
}
