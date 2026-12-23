/* cf-test
purpose = "Keep the tags of separate anonymous union members independent."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
struct S {
  union {
    int a;
    long x;
  };
  union {
    int b;
    short y;
  };
};
constexpr S obj{.x = 40, .b = 2};
int main() { return obj.x + obj.b; }
