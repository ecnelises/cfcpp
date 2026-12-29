/* cf-test
purpose = "Use the enclosing partial specialization and its deduced element type."
clauses = ["temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct X;
template<class T> struct X<T *> {
  struct S;
};
template<class T> struct X<T *>::S {
  T n;
};
int main() {
  X<int *>::S s{42};
  return s.n;
}
