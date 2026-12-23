/* cf-test
purpose = "Bind a reference to a selected overload and invoke it through the reference."
clauses = ["over.over","over.match.oper"]
mode = "run"
result = 42
*/
struct S {
  int n;
};
void plus(S &s) { s.n += 2; }
void plus(long) {}
void operator<<(S &s, void (&fn)(S &)) { fn(s); }
int main() {
  S s{40};
  s << plus;
  return s.n;
}
