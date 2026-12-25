/* cf-test
purpose = "An inherited non-static member can hide a class template parameter."
clauses = ["temp.local", "class.member.lookup", "temp.dep.type"]
mode = "run"
result = 42
*/
struct Base { int value = 42; };
template<int value> struct Derived : Base {
  int run() { return value; }
};
int main() { Derived<1> d; return d.run(); }
