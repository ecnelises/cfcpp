/* cf-test
purpose = "Define a static array of its own class after the class closes."
clauses = ["basic.types", "class.static.data"]
mode = "run"
result = 42
*/
struct S;
struct C {
  int n;
  static C a[];
};
C C::a[] = {{42}};
int main() { return C::a[0].n; }
