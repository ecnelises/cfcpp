/* cf-test
purpose = "Defaulted operations invoke the corresponding operations on each array element."
clauses = ["class.copy.ctor","class.copy.assign"]
mode = "run"
result = 42
*/
struct Part {
  int value;
  Part(int n) : value(n) {}
  Part(const Part& p) : value(p.value+1) {}
  Part& operator=(const Part& p) { value=p.value+2; return *this; }
};
struct Pair {
  Part values[2];
  Pair(int n) : values{n,n} {}
  Pair(const Pair&) = default;
  Pair& operator=(const Pair&) = default;
};
int main() {
  Pair p(18), q(p);
  Pair r(0);
  r=q;
  return r.values[0].value+r.values[1].value;
}
