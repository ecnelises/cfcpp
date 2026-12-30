/* cf-test
purpose = "Keep every element in the complete aggregate containing the chosen array element."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int live;
struct Item {
  int value;
  Item(int i) : value(i) { ++live; }
  ~Item() { --live; }
};
struct Owner {
  Item items[3];
};
bool on() { return false; }
const int &r =
    on() ? Owner{{1, 2, 3}}.items[0].value : Owner{{4, 42, 6}}.items[1].value;
int main() {
  if (live != 3)
    return 1;
  return r;
}
