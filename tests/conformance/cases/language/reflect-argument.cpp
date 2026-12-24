/* cf-test
purpose = "A reflection can be a constant template argument"
clauses = ["expr.reflect", "temp.param", "dcl.type.splice"]
mode = "run"
result = 42
years = [26]
*/
template <auto r> struct S {
  using type = [:r:];
  type x;
};
int main() { return S<^^int>{42}.x; }
