/* cf-test
purpose = "Preserve the numeric code and the string argument through a throw."
clauses = ["syserr.syserr.members","except.throw"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
int main() {
  try {
    throw std::system_error(42, std::generic_category(), std::string("uh"));
  } catch (const std::system_error &e) {
    return e.code().value() == 42 && std::string(e.what()).find("uh") == 0 ? 42
                                                                           : 1;
  }
  return 2;
}
