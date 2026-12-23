/* cf-test
purpose = "Expand template arguments inside the type of the explicit object"
clauses = ["dcl.fct","temp.variadic"]
mode = "run"
result = 42
years = [23,26]
*/
template <class... T> struct S {
  int x;
  int get(this S<T...> &s) { return s.x; }
};
int main() {
  S<int, long> s{42};
  return s.get();
}
