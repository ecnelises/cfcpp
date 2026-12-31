/* cf-test
purpose = "Permit the conversion's own private type alias."
clauses = ["basic.lookup.unqual", "class.access"]
mode = "run"
result = 42
*/
struct Base {
  using I = int;
};
struct A {
private:
  using I = int;

public:
  operator I();
};
class B {
  friend A::operator I();
};
int main() { return 42; }
