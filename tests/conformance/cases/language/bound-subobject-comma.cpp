/* cf-test
purpose = "Sequence the left operand of a comma before constructing the owner."
clauses = ["class.temporary", "expr.comma"]
mode = "run"
result = 42
*/
int destroyed = 0;
struct X {
  int pad;
  int n;
  ~X() { ++destroyed; }
};
int seen;
void touch() { seen = 42; }
const int &v = (touch(), X{1, seen}.n);
int main() { return destroyed ? 1 : v; }
