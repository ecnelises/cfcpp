/* cf-test
purpose = "Two paths to a shared virtual base contribute its members once to a decomposition."
clauses = ["dcl.struct.bind", "class.mi"]
mode = "run"
result = 42
*/
struct Root { int value; };
struct Left : virtual Root {};
struct Right : virtual Root {};
struct Both : Left, Right {};
int main() {
  Both obj;
  obj.value = 40;
  auto &[n] = obj;
  n += 2;
  return obj.value;
}
