/* cf-test
purpose = "Use type-only lookup when an object hides the parameter class."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
struct S {
  int n;
};
template<class T> int f(S, T);
int S;
template<class U> int f(struct S s, U u) { return s.n + u; }
int main() {
  struct S s{40};
  return f(s, 2);
}
