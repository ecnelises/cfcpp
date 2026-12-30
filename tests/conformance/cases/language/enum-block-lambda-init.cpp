/* cf-test
purpose = "Ignore a semicolon in the body of an initializer lambda."
clauses = ["stmt.pre", "stmt.for"]
mode = "run"
result = 42
*/
int main() {
  for (int n =
           []() {
             int i = 42;
             return i;
           }();
       ;)
    return n;
}
