/* cf-test
purpose = "Retain a nested type before a parenthesized declarator."
clauses = ["class.qual", "dcl.fct"]
mode = "run"
result = 42
*/
template<class T> struct A {
  struct B {
    using U = int;
  };
};
A<int>::B::U(f)() { return 42; }
int main() { return f(); }
