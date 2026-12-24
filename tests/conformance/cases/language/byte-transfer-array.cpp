/* cf-test
purpose = "Transfer an array element before the source lifetime ends."
clauses = ["basic.indet", "dcl.init"]
mode = "run"
result = 42
*/
int main() {
  unsigned char bytes[2];
  bytes[1] = bytes[0];
  bytes[0] = 42;
  return bytes[0];
}
