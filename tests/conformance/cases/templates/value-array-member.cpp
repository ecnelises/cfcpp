/* cf-test
purpose = "Public arrays of structural elements contribute to the parameter value"
clauses = ["temp.param","temp.arg.nontype"]
mode = "run"
result = 42
*/
struct V {
  int p[2];
};
template <V v> constexpr int get() { return v.p[0] + v.p[1]; }
int main() { return get<V{{19, 23}}>(); }
