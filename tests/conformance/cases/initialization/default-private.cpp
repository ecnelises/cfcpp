/* cf-test
purpose = "A class with no user-provided constructor is zero-initialized even with private fields."
clauses = ["dcl.init","class.default.ctor"]
mode = "run"
result = 42
*/
class X {
  int n;

public:
  int get() const { return n; }
};
int main() {
  X x{};
  return x.get() + 42;
}
