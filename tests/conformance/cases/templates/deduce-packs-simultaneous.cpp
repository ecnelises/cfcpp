/* cf-test
purpose = "Expand two deduced packs together in one pattern"
clauses = ["temp.deduct.call","temp.variadic"]
mode = "run"
result = 42
hosted = false
*/
template <class X, class Y> struct Pair {
  X a;
  Y b;
};
template <class... X, class... Y> int f(Pair<X, Y>... v) {
  return (v.a + ... + 0) + (v.b + ... + 0);
}
int main() { return f(Pair<int, short>{20, 19}, Pair<short, char>{2, 1}); }
