/* cf-test
purpose = "Deduce from a pointer to the current specialization."
clauses = ["over.match.class.deduct","temp.local"]
mode = "run"
result = 42
*/
template <class T> struct X {
  T n;
  X(T i) : n(i) {}
  X(X *base, int i) : n(base->n + i) {}
};
int main() {
  X<int> first(20);
  X x(&first, 22);
  return x.n;
}
