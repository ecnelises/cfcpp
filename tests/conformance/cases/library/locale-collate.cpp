/* cf-test
purpose = "Compare complete ranges including embedded null characters and their transforms."
clauses = ["locale.collate.members","locale.collate.virtuals"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
int main() {
  auto &f = std::use_facet<std::collate<char>>(std::locale::classic());
  char s[] = {'a', 0, 'z'}, t[] = {'a', 0, 'y'};
  return f.compare(s, s + 3, t, t + 3) > 0 &&
                 f.transform(s, s + 3) > f.transform(t, t + 3) &&
                 f.hash(s, s + 3) == f.hash(s, s + 3)
             ? 42
             : 1;
}
