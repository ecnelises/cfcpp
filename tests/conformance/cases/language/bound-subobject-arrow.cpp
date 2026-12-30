/* cf-test
purpose = "Access through a returned pointer does not extend its argument."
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
const X *get(const X &x) { return &x; }
const int &r = get(X{1, 42})->n;
int main() { return destroyed == 1 ? 42 : 1; }
