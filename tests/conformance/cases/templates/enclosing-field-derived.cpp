/* cf-test
purpose = "A derived inner class has an object for its inherited field."
clauses = ["class.nest"]
mode = "run"
result = 42
*/
struct P {
  int n;
  struct B;
};
struct P::B : P {
  int f() { return n; }
};
int main() { return P::B{{42}}.f(); }
