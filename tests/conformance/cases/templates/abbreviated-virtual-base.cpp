/* cf-test
purpose = "A member function template specialization does not override an inherited virtual member."
clauses = ["dcl.fct", "temp.mem", "class.virtual"]
mode = "run"
result = 42
*/
struct A { virtual int f(int) { return 40; } };
struct B : A { int f(auto) { return 2; } };
int main() {
  B b;
  A &a = b;
  return b.f(0) + a.f(0);
}
