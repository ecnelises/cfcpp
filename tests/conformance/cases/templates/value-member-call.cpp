/* cf-test
purpose = "A deduced member function pointer carries its target in a template invocation"
clauses = ["temp.param","temp.arg.nontype"]
mode = "run"
result = 42
*/
struct X {
  int n;
  int add(int r) const { return n + r; }
};
template <auto f> int g(X x) { return (x.*f)(2); }
int main() { return g<&X::add>(X{40}); }
