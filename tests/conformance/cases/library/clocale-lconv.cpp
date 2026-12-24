/* cf-test
purpose = "Preserve the classic decimal point and unavailable monetary fields."
clauses = ["clocale.syn", "climits.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <climits>
#include <clocale>
#include <cstring>
int main() {
  auto p = std::localeconv();
  if (std::strcmp(p->decimal_point, ".") || *p->grouping || *p->negative_sign)
    return 1;
  if (p->int_frac_digits != CHAR_MAX || p->int_p_sep_by_space != CHAR_MAX ||
      p->n_cs_precedes != CHAR_MAX || p->int_n_sign_posn != CHAR_MAX)
    return 2;
  return std::setlocale(LC_NUMERIC, "POSIX") && std::setlocale(LC_ALL, "") ? 42
                                                                           : 3;
}
