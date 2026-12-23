/* cf-test
purpose = "Value-initialize the temporary denoted by an empty initializer list"
clauses = ["dcl.init.list","dcl.init.ref"]
mode = "run"
result = 42
*/
int main() {
  const int &r{};
  return r + 42;
}
