/* cf-test
purpose = "Preserve a prior grant in the opposite direction."
clauses = ["basic.lookup.unqual", "class.friend"]
mode = "run"
result = 42
*/
struct A {
  using I = int;

private:
  A(I);
  friend class B;
};
class B {
  friend A::A(I);
};
int main() { return 42; }
