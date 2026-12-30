/* cf-test
purpose = "Explicit class alignment coexists with field packing."
clauses = ["class.pre", "dcl.align"]
mode = "run"
result = 42
*/
struct alignas(8) [[gnu::packed]] X {
  char a;
  int b;
};
static_assert(sizeof(X) == 8);
int main() { return 42; }
