/* cf-test
purpose = "Reject an unrelated sentinel when constructing a view."
clauses = ["string.view.cons"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <string>
int main() {
  char a[] = "abc";
  wchar_t b[] = L"abc";
  std::string_view s(a, b); // cf-fail
}
