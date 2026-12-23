/* cf-test
purpose = "Call an enclosing constructor that selects a private anonymous union member."
clauses = ["class.union.anon","class.base.init"]
mode = "run"
result = 42
*/
class S {
  union {
    int i;
    long n;
  };

public:
  S(int v) : i(v) {}
  int read() const { return i; }
};
int main() {
  S a(42);
  return a.read();
}
