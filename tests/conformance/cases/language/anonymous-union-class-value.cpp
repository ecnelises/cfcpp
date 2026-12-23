/* cf-test
purpose = "Initialize an anonymous union member of class type from a braced list."
clauses = ["class.union.anon","dcl.init.aggr"]
mode = "run"
result = 42
*/
struct X {
  int n;
};
struct S {
  int tag;
  union {
    int i;
    X x;
  };
};
constexpr S a{.tag = 2, .x = {40}};
int main() { return a.tag + a.x.n; }
