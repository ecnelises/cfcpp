/* cf-test
purpose = "Form an alias template from the later member type."
clauses = ["expr.prim.id", "temp.alias"]
mode = "run"
result = 42
*/
template<class T> using X = decltype(T::x);
struct A {
  int x;
};
int main() { return X<A>(42); }
