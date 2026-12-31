/* cf-test
purpose = "Keep a static data member qualifier anchored in the global namespace."
clauses = ["dcl.meaning", "class.static.data"]
mode = "run"
result = 42
*/
struct S {
  static int n;
};
int ::S::n = 42;
int main() { return S::n; }
