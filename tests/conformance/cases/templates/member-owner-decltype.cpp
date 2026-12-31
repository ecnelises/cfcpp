/* cf-test
purpose = "Use a separately deduced type in a decltype class qualifier."
clauses = ["dcl.mptr", "temp.deduct.call"]
mode = "run"
result = 42
*/
struct A {
  int x;
};
template<class T> int get(int decltype(T{})::*m, T) { return 42; }
int main() { return get(&A::x, A{}); }
