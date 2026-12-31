/* cf-test
purpose = "Prefer the nominated class's alias in a conversion type."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct Base {
  using I = int;
};
struct A {
  using I = int;
  operator I();
};
class B {
  using I = double;
  friend A::operator I();
};
int main() { return 42; }
