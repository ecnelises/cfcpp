/* cf-test
purpose = "A member defined out of class retains its class scope and implicit object."
clauses = ["class.mfct","class.access"]
mode = "run"
result = 42
*/
class X {
  int n = 42;

public:
  int read() const;
};
int X::read() const { return n; }
int main() {
  X x;
  return x.read();
}
