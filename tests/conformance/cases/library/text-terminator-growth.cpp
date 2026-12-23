/* cf-test
purpose = "Allow the library to reuse private capacity after a growth operation."
clauses = ["string.append","string.insert"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string a = "abc";
  a.insert(a.begin() + 1, 'z');
  a.push_back('q');
  a.append(a.data() + 2, 3);
  return a == "azbcqbcq" ? 42 : 1;
}
