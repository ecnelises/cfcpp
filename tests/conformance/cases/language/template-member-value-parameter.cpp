/* cf-test
purpose = "Bind an integral template argument to a renamed parameter."
clauses = ["temp.mem.func","temp.param"]
mode = "run"
result = 42
*/
template <int N> struct X {
  int f();
};
template <int M> int X<M>::f() { return M; }
int main() { return X<42>().f(); }
