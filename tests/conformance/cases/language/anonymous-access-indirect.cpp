/* cf-test
purpose = "Access the injected member through two levels of inheritance."
clauses = ["class.union.anon", "class.derived"]
mode = "run"
result = 42
*/
struct Base {
protected:
  union {
    int x;
    long y;
  };

public:
  Base() : x(42) {}
};
struct A : Base {};
struct D : A {
  int read() { return x; }
};
int main() { return D{}.read(); }
