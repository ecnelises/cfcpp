/* cf-test
purpose = "Do not fall back to the class after an enum qualifier has selected the wrong enumeration."
clauses = ["expr.ref", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.member"
*/
struct X { enum Value { answer = 42 }; enum Other { another }; };
int main() {
  X x;
  return x.Other::answer; // cf-fail
}
