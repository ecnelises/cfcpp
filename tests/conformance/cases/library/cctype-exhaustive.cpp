/* cf-test
purpose = "Classify every unsigned byte and EOF in the initial C locale."
clauses = ["cctype.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cctype>
int main() {
  for (int c = -1; c <= 255; ++c) {
    bool u = c >= 'A' && c <= 'Z', l = c >= 'a' && c <= 'z',
         d = c >= '0' && c <= '9';
    bool graph = c >= 33 && c <= 126, space = c == ' ' || (c >= 9 && c <= 13);
    if (bool(std::isalpha(c)) != (u || l) || bool(std::isdigit(c)) != d ||
        bool(std::isalnum(c)) != (u || l || d))
      return 1;
    if (bool(std::isupper(c)) != u || bool(std::islower(c)) != l ||
        bool(std::isxdigit(c)) != (d || (u && c <= 'F') || (l && c <= 'f')))
      return 2;
    if (bool(std::isprint(c)) != (graph || c == ' ') ||
        bool(std::ispunct(c)) != (graph && !d && !u && !l) ||
        bool(std::isgraph(c)) != graph)
      return 3;
    if (bool(std::isspace(c)) != space ||
        bool(std::isblank(c)) != (c == ' ' || c == '\t') ||
        bool(std::iscntrl(c)) != ((c >= 0 && c <= 31) || c == 127))
      return 4;
  }
  return 42;
}
