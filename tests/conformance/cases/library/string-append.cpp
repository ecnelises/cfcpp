/* cf-test
purpose = "Appending a counted character sequence preserves interior null characters."
clauses = ["string.append","string.access"]
mode = "run"
result = 0
hosted = true
*/
#include <string>
int main() {
    std::string s = "a";
    s.append("b\0c", 3);
    return s.size() == 4 && s[2] == '\0' && s[3] == 'c' && s.data()[4] == '\0' ? 0 : 1;
}
