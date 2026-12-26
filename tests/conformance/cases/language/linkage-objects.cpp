/* cf-test
purpose = "Treat an unbraced linkage declaration as extern and the same declaration in braces as a definition."
clauses = ["dcl.link", "basic.def"]
mode = "run"
result = 42
*/
extern "C" int count;
extern "C" int count;
extern "C" {
int count;
static int offset = 40;
}
extern "C" int count;
int main() {
  if (count != 0)
    return 1;
  count += 2;
  return offset + count;
}
