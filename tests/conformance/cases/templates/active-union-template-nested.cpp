/* cf-test
purpose = "Retain a nested union selection in the identity of a structural class argument"
clauses = ["temp.type","class.union"]
mode = "run"
result = 42
hosted = false
*/
union U {
  int a;
  int b;
};
struct V {
  U u;
};
template <V v> const V *id() { return &v; }
int main() { return id<V{{.a = 3}}>() != id<V{{.b = 3}}>() ? 42 : 0; }
