/* cf-test
purpose = "Import alias and aggregate class templates using unsigned, bool, unsigned long, and long long parameters with comparison and logical defaults."
clauses = ["module.import", "temp.arg.nontype", "temp.inst"]
mode = "run"
result = 42
units = ["units/integral_templates.cppm"]
*/
import integral_templates;

int main() {
  itpl::Block<char, 4u> a{};
  itpl::Block<char, 2u> b{};
  itpl::Matrix<char, 40UL> m{};
  itpl::Frame<char, 0x1eU> f{};
  itpl::Flags<char> fl{};
  return (sizeof(a) == 5 && sizeof(b) == 2 && sizeof(m) == 42 &&
          sizeof(f) == 42 && sizeof(fl) == 3)
             ? 42
             : 1;
}
