/* cf-test
purpose = "Permit a nested class to name the private using-declaration."
clauses = ["class.access.spec", "class.access.nest"]
mode = "run"
result = 42
*/
struct B {
public:
  static constexpr int f(int i) { return i + 1; }
};
struct Top : public B {
private:
  using B::f;

public:
  struct N {
    static int call() { return f(41); }
  };
};
int main() { return Top::N::call(); }
