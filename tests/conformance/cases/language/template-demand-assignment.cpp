/* cf-test
purpose = "Consult assignment operators of a class first used through a reference."
clauses = ["temp.inst","over.match.oper"]
mode = "run"
result = 42
*/
template <class T> struct A {
  int n;
  A &operator=(int i) {
    n = i;
    return *this;
  }
};
void mutate(A<int> &a) { a = 42; }
int main() {
  A<int> a{1};
  mutate(a);
  return a.n;
}
