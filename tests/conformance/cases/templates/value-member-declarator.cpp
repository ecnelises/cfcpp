/* cf-test
purpose = "The identifier of a member function pointer can precede its argument list and cv-qualifiers"
clauses = ["temp.param","temp.arg.nontype"]
mode = "run"
result = 42
*/
struct X {
  int x;
  int add(int y) const { return x + y; }
};
template <int (X::*F)(int) const> int invoke(X x) { return (x.*F)(2); }
int main() { return invoke<&X::add>(X{40}); }
