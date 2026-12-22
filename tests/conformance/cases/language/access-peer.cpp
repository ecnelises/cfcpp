/* cf-test
purpose = "A class member may read private members on another object of the same class."
clauses = ["class.access"]
mode = "run"
result = 42
*/
class X {
  int n = 21;

public:
  int add(X v) { return n + v.n; }
};
int main() {
  X x;
  return x.add(x);
}
