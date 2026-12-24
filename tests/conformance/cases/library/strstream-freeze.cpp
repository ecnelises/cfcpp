/* cf-test
purpose = "Frozen buffers keep available space and transfer destruction to the caller."
clauses = ["depr.ostrstream.cons", "depr.ostrstream.members", "depr.strstreambuf.members"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <strstream>

int main() {
  char *result;
  {
    std::ostrstream s;
    s << "hello" << std::ends;
    result = s.str();
    if (!result || result[5] || s.pcount() != 6)
      return 1;
  }
  int answer = result[0] == 'h' && result[4] == 'o' ? 42 : 2;
  delete[] result;
  std::strstreambuf b(128);
  b.freeze();
  if (b.sputc('a') != -1 || b.str() != nullptr)
    return 3;
  b.freeze(false);
  b.sputc('a');
  char *p = b.str();
  if (b.sputc('b') != 'b' || p[1] != 'b')
    return 4;
  b.freeze(false);
  return answer;
}
