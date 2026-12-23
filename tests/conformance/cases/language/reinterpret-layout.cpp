/* cf-test
purpose = "A reference reinterpretation aliases the original array with no user conversion."
clauses = ["expr.reinterpret.cast"]
mode = "run"
result = 42
*/
struct Storage {
  int words[2];
  operator int &() { return words[1]; }
};
int main() {
  Storage data{{7, 40}};
  auto &view = reinterpret_cast<int(&)[2]>(data);
  view[0] = 2;
  int *start = reinterpret_cast<int *>(&view);
  return start[0] + data.words[1];
}
