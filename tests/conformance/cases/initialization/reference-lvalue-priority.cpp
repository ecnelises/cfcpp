/* cf-test
purpose = "Direct binding to a compatible lvalue precedes creating a temporary, even with a better object conversion for the value overload."
clauses = ["dcl.init.ref", "over.match.ref", "class.conv.fct"]
mode = "run"
result = 42
*/
struct Source;
struct Base { int n; };
struct Target : Base {
  Target(Source &) = delete;
  Target(int value) : Base{value} {}
};
struct Source {
  Target *p;
  operator Target &() const { return *p; }
  operator Target() { return 1; }
};
struct Number {
  int *p;
  operator int &() const { return *p; }
  operator int() { return 2; }
};
int main() {
  Target t(21);
  Source s{&t};
  Number num{&t.n};
  const Target &a = s;
  const Base &b = s;
  const int &c(num);
  if (&a != &t || &b != static_cast<Base *>(&t) || &c != &t.n)
    return 1;
  return a.n + c;
}
