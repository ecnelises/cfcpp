/* cf-test
purpose = "Retain the first active variable while entering the scope of the next."
clauses = ["stmt.dcl", "basic.life"]
mode = "run"
result = 42
*/
int main() {
  int k = 1;
  goto first;
  int x;
first:
  x = 40;
  goto second;
  int y;
second:
  y = 2;
  return x + y;
}
