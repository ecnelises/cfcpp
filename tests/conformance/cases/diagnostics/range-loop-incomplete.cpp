/* cf-test
purpose = "A forward declaration does not provide a complete range class."
clauses = ["stmt.ranged", "basic.types"]
mode = "diagnose"
code = "E.type.incomplete"
*/
struct D;
extern D &a;
int *begin(D &);
int *end(D &);
void f() {
  for (auto &x : a) // cf-fail
    (void)x;
}
struct D {};
D d;
D &a = d;
int arr[1];
int *begin(D &) { return arr; }
int *end(D &) { return arr + 1; }
int main() {
  f();
  return 42;
}
