/* cf-test
purpose = "Assign a temporary with the implicit move instead of a scalar conversion"
clauses = ["class.copy.assign","over.match.oper","over.match.best"]
mode = "run"
result = 42
*/
struct S {
  int n;
  operator int() const { return n; }
  const S &operator=(int v) const { return *this; }
};
int main() { return (S{0} = S{42}).n; }
