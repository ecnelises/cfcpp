/* cf-test
purpose = "Compare the active alternatives of consecutive anonymous unions when identifying a template parameter object."
clauses = ["temp.type", "temp.arg.nontype", "class.union.anon"]
mode = "run"
result = 42
*/
struct Choice {
  union {
    int x;
    int y;
  };
  union {
    int a;
    int b;
  };
};
template<Choice C> const Choice *address() { return &C; }
int main() {
  auto *l = address<Choice{{20}, {22}}>();
  auto *r = address<Choice{.y = 20, .b = 22}>();
  if (l == r || l != address<Choice{.x = 20, .a = 22}>())
    return 1;
  if (l->x != r->y || l->a != r->b)
    return 2;
  return l->x + r->b;
}
