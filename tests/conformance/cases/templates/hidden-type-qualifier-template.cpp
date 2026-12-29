/* cf-test
purpose = "A nested-name-specifier in a class template bypasses a same-named member."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
struct M {
  using A = int;
};
template<class T> struct X {
  int M;
  M::A a;
};
int main() { return X<int>{3, 42}.a; }
