/* cf-test
purpose = "Append, insert, replace and assign from a counted character range."
clauses = ["string.append","string.insert","string.replace","string.assign"]
mode = "run"
result = 42
hosted = true
reference_requires = { __cpp_lib_containers_ranges = 202202 }
years = [23,26]
*/
#include <string>
int main() {
  std::string a = "a";
  char r[] = {'b', 'c'};
  a.append_range(r);
  auto p = a.insert_range(a.begin(), r);
  if (*p != 'b' || a != "bcabc")
    return 1;
  a.replace_with_range(p, p + 2, r);
  a.assign_range(r);
  return a == "bc" ? 42 : 2;
}
