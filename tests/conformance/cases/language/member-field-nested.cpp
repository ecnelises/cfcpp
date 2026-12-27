/* cf-test
purpose = "Zero-initialization before a defaulted constructor reaches member pointers in nested arrays and bases."
clauses = ["dcl.init", "class.default.ctor", "conv.mem"]
mode = "run"
result = 42
*/
struct Item { int value; };
using P = int Item::*;
struct Cell { int count; P ptr; };
struct Row { Cell cells[5]; };
struct Base { P key; };
struct Page : Base {
  Row rows[3];
  P extra[5];
  Page() = default;
};
Page page;
bool check(const Page &p) {
  if (p.key || p.extra[0] || p.extra[4])
    return false;
  for (int i = 0; i != 3; ++i)
    for (int j = 0; j != 5; ++j)
      if (p.rows[i].cells[j].ptr || p.rows[i].cells[j].count)
        return false;
  return true;
}
int main() {
  Page local{};
  return check(local) && check(page) ? 42 : 1;
}
