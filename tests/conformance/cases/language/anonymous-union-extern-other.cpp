/* cf-test
purpose = "An ordinary extern declaration and a union member in another namespace keep separate identities."
clauses = ["class.union.anon", "basic.link"]
mode = "run"
result = 42
years = [23, 26]
*/
extern int value;
namespace inner { static union { int value; }; }
int value = 22;
extern int value;
int main() {
  inner::value = 20;
  return value + inner::value;
}
