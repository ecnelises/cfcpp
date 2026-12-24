/* cf-test
purpose = "Publish the text encoding feature-test macro from its header and version."
clauses = ["text.encoding.members", "version.syn"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <text_encoding>
static_assert(__cpp_lib_text_encoding == 202306L);
#include <version>
static_assert(__cpp_lib_text_encoding == 202306L);
int main() { return 42; }
