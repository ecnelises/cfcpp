/* cf-test
purpose = "Out-of-class constructors and destructors use the class declaration and its access rights."
clauses = ["class.ctor","class.dtor","class.access"]
mode = "run"
result = 42
*/
class X {
  int value;

public:
  X(int n);
  ~X();
  int get() const;
};
X::X(int n) : value(n) {}
X::~X() {}
int X::get() const { return value; }
int main() {
  X x(42);
  return x.get();
}
