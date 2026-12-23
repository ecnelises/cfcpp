/* cf-test
purpose = "Replace classification with an owned, modified copy of the classic table."
clauses = ["facet.ctype.char.statics","facet.ctype.char.dtor"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
struct colon : std::ctype<char> {
  static mask *make() {
    mask *p = new mask[table_size];
    for (std::size_t i = 0; i != table_size; ++i)
      p[i] = classic_table()[i];
    p[':'] |= space;
    return p;
  }
  colon() : std::ctype<char>(make(), true) {}
};
int main() {
  std::locale loc(std::locale::classic(), new colon);
  return std::isspace(':', loc) && std::isdigit('9', loc) &&
                 !std::isspace(':', std::locale::classic())
             ? 42
             : 1;
}
