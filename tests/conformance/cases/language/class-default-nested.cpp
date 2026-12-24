/* cf-test
purpose = "Retain the nested class and parameter scopes until the enclosing layout is available."
clauses = ["class.mem", "dcl.fct.default"]
mode = "run"
result = 42
*/
struct Outer {
  struct Inner {
    static int amount(short x,
                      int n = sizeof(x) + sizeof(Outer) + sizeof(Unit)) {
      return n;
    }
    using Unit = int;
  };
  int data[9];
};
int main() { return Outer::Inner::amount(9); }
