/* cf-test
purpose = "Discard and destroy a class result of a member assignment that accepts its source by reference."
clauses = ["class.copy.assign", "class.temporary"]
mode = "run"
result = 42
*/
int count;
struct Result {
  int n;
  ~Result() { count += n; }
};
struct Item {
  int n;
  Result operator=(const Item& other) {
    n = other.n;
    return Result{n};
  }
};
struct Row { Item items[2]; };
int main() {
  Row a{}, b{{{14}, {28}}};
  a = b;
  return count;
}
