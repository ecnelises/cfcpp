/* cf-test
purpose = "Bind directly to the preexisting object when the temporary branch is not selected."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int live;
struct X {
  int a = 1, b = 2;
  ~X() { --live; }
  X() { ++live; }
};
int use = 42;
bool no() { return false; }
const int &r = no() ? X{}.a : static_cast<int &&>(use);
int main() {
  if (live || &r != &use)
    return 1;
  return r;
}
