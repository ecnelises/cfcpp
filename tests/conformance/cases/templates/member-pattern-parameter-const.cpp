/* cf-test
purpose = "Preserve cv-qualification across elaborated spellings."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
struct S {
  int n;
};
template<class T> int f(const struct S &, T);
template<class T> int f(S const &s, T v) { return s.n + v; }
int main() { return f(S{40}, 2); }
