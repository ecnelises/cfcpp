/* cf-test
purpose = "A fixed class typedef can spell an empty member parameter list."
clauses = ["temp.alias"]
mode = "run"
result = 42
*/
template<class T> struct A {
  typedef void V;
  int f(V) { return 42; }
};
int main() { return A<int>{}.f(); }
