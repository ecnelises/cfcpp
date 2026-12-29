/* cf-test
purpose = "Use a renamed enclosing constant template parameter."
clauses = ["temp.mem.class"]
mode = "run"
result = 42
*/
template<int N> struct X {
  struct S;
};
template<int M> struct X<M>::S {
  int f() { return M; }
};
int main() { return X<42>::S{}.f(); }
