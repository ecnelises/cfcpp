/* cf-test
purpose = "Ignore a single friend specifier naming a non-class type."
clauses = ["class.friend", "class.mem"]
mode = "run"
result = 42
years = [20, 23, 26]
*/
class X {
  friend int;
};
int main() { return 42; }
