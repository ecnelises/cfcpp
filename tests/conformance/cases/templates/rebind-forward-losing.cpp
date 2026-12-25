/* cf-test
purpose = "A losing specialization seen before the template body does not need its definition."
clauses = ["temp.inst", "over.match.best"]
mode = "run"
result = 42
*/
template<class T> int get(T);
int get(int) { return 42; }
int use() { return get(1); }
template<class U> int get(U) {
  static_assert(sizeof(U) == 0);
  return 0;
}
int main() { return use(); }
