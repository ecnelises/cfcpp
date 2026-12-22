/* cf-test
purpose = "A shift followed by a bitwise operation remains wrapped"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
int main() { return ((std::cw<23> << std::cw<1>)^std::cw<4>).value; }
