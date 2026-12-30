/* cf-test
purpose = "Share an anonymous union through a virtual diamond."
clauses = ["class.union.anon", "class.mi"]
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
struct A : virtual Base {};
struct B : virtual Base {};
struct D : A, B {
  int f() { return x; }
};
int main() { return D{}.f(); }
