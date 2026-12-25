/* cf-test
purpose = "Check the return type in the context of a friend defined at namespace scope"
clauses = ["class.access", "class.friend"]
mode = "run"
result = 42
*/
class Data {
  using Key = int;
  friend Key get(Data);
};
Data::Key get(Data) { return 42; }
int main() { return get(Data{}); }
