/* cf-test
purpose = "Do not extend a temporary through a member of reference type."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int value = 42, destroyed = 0;
struct R {
  int &ref;
  ~R() { ++destroyed; }
};
const int &r = R{value}.ref;
int main() { return destroyed == 1 ? r : 1; }
