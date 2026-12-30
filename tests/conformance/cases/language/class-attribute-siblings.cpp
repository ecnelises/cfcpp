/* cf-test
purpose = "Packing stops at the end of the annotated class."
clauses = ["class.pre", "class.mem"]
mode = "run"
result = 42
*/
struct [[gnu::packed]] X {
  char a;
  int b;
};
struct Y {
  char a;
  int b;
};
static_assert(sizeof(X) == 5 && sizeof(Y) == 8);
int main() { return 42; }
