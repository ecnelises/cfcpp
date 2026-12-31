/* cf-test
purpose = "Find a public alias in the granting scope when member lookup fails."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct A {
  A(int);
};
class B {
public:
  using I = int;
  friend A::A(I);
};
int main() { return 42; }
