/* cf-test
purpose = "Expand a pack of temporary objects into an empty initializer."
clauses = ["temp.variadic","dcl.ambig.res"]
mode = "run"
result = 42
*/
struct S {
  int x = 42;
};
template <class... A> int f() {
  S obj(A{}...);
  return obj.x;
}
int main() { return f<>(); }
