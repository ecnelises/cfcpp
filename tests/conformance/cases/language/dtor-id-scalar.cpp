/* cf-test
purpose = "Use an alias template specialization for a scalar pseudo-destructor call."
clauses = ["expr.prim.id.dtor", "expr.call", "temp.alias"]
mode = "run"
result = 42
*/
template<class T> using Value = T;
int main() {
  int n = 42;
  int *p = &n;
  int r = n;
  p->~Value<int>();
  return r;
}
