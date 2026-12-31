/* cf-test
purpose = "Adjust the object for a conversion in a secondary base."
clauses = ["over.call.object", "class.derived"]
mode = "run"
result = 42
*/
using Fn = int (*)(int);
int add(int x) { return x + 2; }
int other(int) { return 0; }
struct Pad { long long pad = 0; };
struct Base {
  int n = 5;
  operator Fn() const { return n == 5 ? add : other; }
};
struct Task : Pad, Base {};
int main() { return Task{}(40); }
