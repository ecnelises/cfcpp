/* cf-test
purpose = "Form a pointer to a protected member using the derived class name."
clauses = ["class.union.anon", "class.protected"]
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
struct D : Base {
  int f() {
    auto p = &D::x;
    return this->*p;
  }
};
int main() { return D{}.f(); }
