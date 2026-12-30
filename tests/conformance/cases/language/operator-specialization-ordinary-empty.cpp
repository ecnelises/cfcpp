/* cf-test
purpose = "Deduce a call parameter after an empty argument list in an ordinary class."
clauses = ["temp.expl.spec", "temp.deduct.decl"]
mode = "run"
result = 42
*/
struct X {
  template<class T> int operator()(T) { return 1; }
};
template<> int X::operator()<>(int) { return 42; }
int main() { return X{}(1); }
