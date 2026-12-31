/* cf-test
purpose = "Expand a pack of type alignment-specifiers."
clauses = ["dcl.align", "temp.variadic"]
mode = "run"
result = 42
*/
template<class... T> int f() {
  alignas(T...) int v = 42;
  return v;
}
int main() { return f<int, long long>(); }
