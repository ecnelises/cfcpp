/* cf-test
purpose = "Ignore invalid digits outside the selected part of the string."
clauses = ["bitset.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
int main() {
  std::bitset<5> b(std::string("xx110zy"), 2, 3);
  return b.to_ullong() == 6 ? 42 : 1;
}
