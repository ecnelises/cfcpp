/* cf-test
purpose = "Match a pointer return type across a class definition."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class T> struct S *f(T);
struct S {
  int n;
};
template<class T> S *f(T v) { return v; }
int main() {
  S s{42};
  return f(&s)->n;
}
